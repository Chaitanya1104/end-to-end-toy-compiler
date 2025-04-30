#include "code_gen.h"
#include <algorithm>
vector<BasicBlock> basic_blocks;
RegisterManager regman;
MemoryManager memman;
vector<Address*> param_stack;
map<string, vector<string>> function_parameters;

map<string, string> string_list;
int string_label_counter = 0;
map<string,string> globl_var;

int find_block_containing(long long int line_no) {
    for (int i = 0; i < basic_blocks.size(); ++i) {
        for (auto &[instr, instr_line] : basic_blocks[i].instructions) {
            if (instr_line == line_no) return i;
        }
    }
    return -1;  // Not found
}

void build_basic_blocks() {
    set<long long int> leaders;
    if (!tac_code.empty())
        leaders.insert(tac_code[0].second);  // First instruction is always a leader

    // Find leaders
    for (auto instr : tac_code) {
        GOTO_ *gotoInstr = dynamic_cast<GOTO_ *>(instr.first);
        RETURN *returnInstr = dynamic_cast<RETURN *>(instr.first);

        if (gotoInstr != nullptr) {
            if (gotoInstr->instr_no != 0)
                leaders.insert(gotoInstr->instr_no);  // Target is leader
            if ((instr.second + 1) <= instruction_count)
                leaders.insert(instr.second + 1);
        }
        if (returnInstr != nullptr) {
            if ((instr.second + 1) <= instruction_count)
                leaders.insert(instr.second + 1);
        }
    }

    // Group into basic blocks
    vector<pair<_3ac *, long long int>> current_block;
    for (auto &[instr, line_no] : tac_code) {
        if (leaders.find(line_no) != leaders.end()) {
            if (!current_block.empty()) {
                basic_blocks.push_back({current_block, {}, {}});
                current_block.clear();
            }
        }
        current_block.push_back({instr, line_no});
    }
    if (!current_block.empty()) {
        basic_blocks.push_back({current_block, {}, {}});
    }

    // Build control flow edges
    for (int i = 0; i < basic_blocks.size(); ++i) {
        BasicBlock &block = basic_blocks[i];
        if (block.instructions.empty()) continue;

        _3ac *last_instr = block.instructions.back().first;
        GOTO_ *g = dynamic_cast<GOTO_ *>(last_instr);
        RETURN *r = dynamic_cast<RETURN *>(last_instr);

        if (g != nullptr) {
            if (g->res == nullptr) {  // Unconditional GOTO
                int target_block = find_block_containing(g->instr_no);
                if (target_block != -1) {
                    block.successors.push_back(target_block);
                    basic_blocks[target_block].predecessors.push_back(i);
                }
            }
            else {  // Conditional jump
                int target_block = find_block_containing(g->instr_no);
                if (target_block != -1) {
                    block.successors.push_back(target_block);
                    basic_blocks[target_block].predecessors.push_back(i);
                }
                if (i + 1 < basic_blocks.size()) {  // Fallthrough block
                    block.successors.push_back(i + 1);
                    basic_blocks[i + 1].predecessors.push_back(i);
                }
            }
        }
        else if (r != nullptr) {
            // RETURN ends control, no successors
        }
        else {
            // Fallthrough to next block
            if (i + 1 < basic_blocks.size()) {
                block.successors.push_back(i + 1);
                basic_blocks[i + 1].predecessors.push_back(i);
            }
        }
    }
}

void compute_next_use() {
    for (auto &block : basic_blocks) {
        map<string, LiveInfo> live_table;

        // Walk instructions BACKWARD
        for (int i = block.instructions.size() - 1; i >= 0; --i) {
            auto &[instr, line_no] = block.instructions[i];

            AnnotatedInstruction annotated;
            annotated.instr = instr;
            annotated.line_no = line_no;
            annotated.live_variables = live_table;  // Copy current live info

            Quad* q = dynamic_cast<Quad*>(instr);
            if (q != nullptr) {
                // If there's a result (written variable)
                if (q->result != nullptr && q->result->type == VAR) {
                    live_table[q->result->name] = {false, -1};  // overwritten
                }

                // arg1
                if (q->arg1 != nullptr && q->arg1->type == VAR) {
                    live_table[q->arg1->name] = {true, line_no};
                }
                // arg2
                if (q->arg2 != nullptr && q->arg2->type == VAR) {
                    live_table[q->arg2->name] = {true, line_no};
                }
            }

            // You can extend this logic to GOTO_, RETURN, etc later if needed

            block.annotated_instructions.push_back(annotated);
        }

        // Important: reverse annotated_instructions to restore normal order
        reverse(block.annotated_instructions.begin(), block.annotated_instructions.end());
    }
}

void store_result(Address* result, string from_reg) {
    if (!result) return;

    string res_reg = regman.get_register_for_var(result->name);
    if (res_reg == "") {
        res_reg = regman.get_free_register(result->name);
        if (res_reg != "") {
            printf("\tmov %s, %s\n", res_reg.c_str(), from_reg.c_str());
            memman.addr_descr[result->name].push_back(res_reg);
        }
        else {
            memman.assign_memory(result->name);
            printf("\tmov qword ptr [rbp%+lld], %s\n", memman.get_offset(result->name), from_reg.c_str());

        }
    }
    else {
        printf("\tmov %s, %s\n", res_reg.c_str(), from_reg.c_str());
    }
}

string load_operand(Address* addr) {
    if (!addr) return "";

    string reg = regman.get_register_for_var(addr->name);
    if (reg != "") {
        return reg;
    }

    reg = regman.get_free_register(addr->name);
    if (reg != "") {
        if (isdigit(addr->name[0]) || addr->name[0] == '-') {
            // Immediate
            printf("\tmov %s, %s\n", reg.c_str(), addr->name.c_str());
        }
        else if(addr->name[0] == '\''){
            printf("\tmov %s, %d\n", reg.c_str(), (int)addr->name[1]);
        } 
        else {
            // Variable from memory
            memman.assign_memory(addr->name);
            printf("\tmov %s, qword ptr [rbp%+lld]\n", reg.c_str(), memman.get_offset(addr->name));
            memman.addr_descr[addr->name].push_back(reg);
        }
        return reg;
    }
    if(regman.in_use["r11"]){
        store_result(new Address(regman.reg_to_var["r10"],VAR),"r10");  // Store in memory if no free register
        regman.free_register("r10");
        return "r10";
    }
    else{
        store_result(new Address(regman.reg_to_var["r11"],VAR),"r11");  // Store in memory if no free register
        regman.free_register("r11");
        // printf("// No free register! Spilling needed!\n");
        return "r11";
    }
    
}

void generate_goto(GOTO_* g, long long int line_no) {
    if (!g) return;
    if (g->res == nullptr) {
        // Unconditional jump
        printf("\tjmp L%lld\n", g->instr_no);
    }
    else {
        // Conditional jump
        string cond_reg = load_operand(g->res); // load T1 or whatever variable
        printf("\tcmp %s, 0\n", cond_reg.c_str());

        if (g->condition) {
            printf("\tjne L%lld\n", g->instr_no); // jump if not zero (True)
        } else {
            printf("\tje L%lld\n", g->instr_no);  // jump if zero (False)
        }
    }
}

void perform_bitwise(string op, string dest_reg, string src_reg) {
    // Always copy dest to temp first
    string temp_reg = regman.get_free_register("");
    if (temp_reg == "") {
        // printf("// No free register for bitwise temp copy!\n");
        temp_reg = dest_reg;  // fallback (dangerous)
        if(!regman.in_use["r10"]){
            store_result(new Address(regman.reg_to_var["r10"],VAR),"r10");  // Store in memory if no free register
            regman.free_register("r10");
            temp_reg = "r10";
        }
        else if(!regman.in_use["r11"]){
            store_result(new Address(regman.reg_to_var["r11"],VAR),"r11");  // Store in memory if no free register
            regman.free_register("r11");
            temp_reg = "r11";
        }
        else{
            store_result(new Address(regman.reg_to_var["r9"],VAR),"r9");  // Store in memory if no free register
            regman.free_register("r9");
            temp_reg = "r9";
        }
    } else {
        printf("\tmov %s, %s\n", temp_reg.c_str(), dest_reg.c_str());
    }

    if (op == "&") {
        printf("\tand %s, %s\n", temp_reg.c_str(), src_reg.c_str());
    }
    else if (op == "|") {
        printf("\tor %s, %s\n", temp_reg.c_str(), src_reg.c_str());
    }
    else if (op == "^") {
        printf("\txor %s, %s\n", temp_reg.c_str(), src_reg.c_str());
    }
}

string get_8bit_register(string full_reg) {
    if (full_reg == "rax") return "al";
    if (full_reg == "rbx") return "bl";
    if (full_reg == "rcx") return "cl";
    if (full_reg == "rdx") return "dl";
    if (full_reg == "rsi") return "sil";
    if (full_reg == "rdi") return "dil";
    if (full_reg == "rbp") return "bpl";
    if (full_reg == "rsp") return "spl";
    if (full_reg[0] == 'r' && isdigit(full_reg[1])) {
        return full_reg + "b";  // r8 -> r8b, r9 -> r9b, r10 -> r10b, etc
    }
    return full_reg;  // fallback
}

void perform_comparison(string op, string reg1, string reg2, Address* result) {
    printf("\tcmp %s, %s\n", reg1.c_str(), reg2.c_str());

    string dest_reg = regman.get_register_for_var(result->name);
    if (dest_reg == "") {
        dest_reg = regman.get_free_register(result->name);
    }

    if (dest_reg == "") {
        if(!regman.in_use["r10"]){
            store_result(new Address(regman.reg_to_var["r10"],VAR),"r10");  // Store in memory if no free register
            regman.free_register("r10");
            dest_reg = "r10";
        }
        else if(!regman.in_use["r11"]){
            store_result(new Address(regman.reg_to_var["r11"],VAR),"r11");  // Store in memory if no free register
            regman.free_register("r11");
            dest_reg = "r11";
        }
        else{
            store_result(new Address(regman.reg_to_var["r9"],VAR),"r9");  // Store in memory if no free register
            regman.free_register("r9");
            dest_reg = "r9";
        }
    }

    string dest8 = get_8bit_register(dest_reg);

    if (op == "==") {
        printf("\tsete %s\n", dest8.c_str());
    }
    else if (op == "!=") {
        printf("\tsetne %s\n", dest8.c_str());
    }
    else if (op == "<") {
        printf("\tsetl %s\n", dest8.c_str());
    }
    else if (op == "<=") {
        printf("\tsetle %s\n", dest8.c_str());
    }
    else if (op == ">") {
        printf("\tsetg %s\n", dest8.c_str());
    }
    else if (op == ">=") {
        printf("\tsetge %s\n", dest8.c_str());
    }

    // Extend 8-bit result to full 64-bit
    printf("\tmovzx %s, %s\n", dest_reg.c_str(), dest8.c_str());
}


string perform_shift(string op, string dest_reg, string src_reg) {
    // Step 1: Allocate a temp register for destination
    string temp_reg = regman.get_free_register("temp_shift");

    if (temp_reg == "") {
        if (!regman.in_use["r10"]) {
            store_result(new Address(regman.reg_to_var["r10"], VAR), "r10");
            regman.free_register("r10");
            temp_reg = "r10";
        }
        else if (!regman.in_use["r11"]) {
            store_result(new Address(regman.reg_to_var["r11"], VAR), "r11");
            regman.free_register("r11");
            temp_reg = "r11";
        }
        else {
            store_result(new Address(regman.reg_to_var["r9"], VAR), "r9");
            regman.free_register("r9");
            temp_reg = "r9";
        }
    }

    // Step 2: Move dest_reg to temp_reg
    printf("\tmov %s, %s\n", temp_reg.c_str(), dest_reg.c_str());

    // Step 3: Handle shift
    if (isdigit(src_reg[0]) || src_reg[0] == '-') {
        // Immediate shift amount
        if (op == "<<") {
            printf("\tshl %s, %s\n", temp_reg.c_str(), src_reg.c_str());
        }
        else if (op == ">>") {
            printf("\tshr %s, %s\n", temp_reg.c_str(), src_reg.c_str());
        }
    }
    else {
        // src_reg is variable (register value)

        // Spill rcx safely before using
        if (regman.reg_to_var.find("rcx") != regman.reg_to_var.end() && regman.in_use["rcx"]) {
            store_result(new Address(regman.reg_to_var["rcx"], VAR), "rcx");
            regman.free_register("rcx");
        }

        printf("\tmov rcx, %s\n", src_reg.c_str());

        if (op == "<<") {
            printf("\tshl %s, cl\n", temp_reg.c_str());
        }
        else if (op == ">>") {
            printf("\tshr %s, cl\n", temp_reg.c_str());
        }

        regman.in_use["rcx"] = true; 
        regman.reg_to_var["rcx"] = "shift_temp"; 
    }

    regman.in_use[temp_reg] = true; // Mark temp register as used
    return temp_reg; // Return temp register containing shifted result
}

string perform_arithmetic(string op, string dest_reg, string src_reg) {
    // Step 1: Move dest_reg into a temporary register
    string temp_reg = regman.get_free_register("temp_arith");

    if (temp_reg == "") {
        if (!regman.in_use["r10"]) {
            store_result(new Address(regman.reg_to_var["r10"], VAR), "r10");
            regman.free_register("r10");
            temp_reg = "r10";
        }
        else if (!regman.in_use["r11"]) {
            store_result(new Address(regman.reg_to_var["r11"], VAR), "r11");
            regman.free_register("r11");
            temp_reg = "r11";
        }
        else {
            store_result(new Address(regman.reg_to_var["r9"], VAR), "r9");
            regman.free_register("r9");
            temp_reg = "r9";
        }
    }

    printf("\tmov %s, %s\n", temp_reg.c_str(), dest_reg.c_str());

    // Step 2: Perform operation on temp_reg
    if (op == "+") {
        printf("\tadd %s, %s\n", temp_reg.c_str(), src_reg.c_str());
    }
    else if (op == "-") {
        printf("\tsub %s, %s\n", temp_reg.c_str(), src_reg.c_str());
    }
    else if (op == "*") {
        printf("\timul %s, %s\n", temp_reg.c_str(), src_reg.c_str());
    }
    else if (op == "/") {
        if (temp_reg != "rax") {
            printf("\tmov rax, %s\n", temp_reg.c_str());
        }
        printf("\tcqo\n");  // Sign extend rax into rdx:rax
        printf("\tidiv %s\n", src_reg.c_str());
        temp_reg = "rax";   // result is now in rax
    }
    else if (op == "%") {
        if (temp_reg != "rax") {
            printf("\tmov rax, %s\n", temp_reg.c_str());
        }
        printf("\tcqo\n");   // Sign extend rax into rdx:rax
        printf("\tidiv %s\n", src_reg.c_str());
        temp_reg = "rdx";    // remainder (modulo) is in rdx after idiv
    }

    regman.in_use[temp_reg] = true; // Mark the temp register in use

    return temp_reg;   // Return the register holding the result
}


void handle_immediate(Address* src, Address* dest) {
    if (!src || !dest) return;

    if (!isdigit(src->name[0]) && src->name[0] != '-' && src->name[0] != '\'') {
        printf("// Error: Not an immediate value\n");
        return;
    }

    string dest_reg = regman.get_register_for_var(dest->name);
    if (dest_reg == "") {
        dest_reg = regman.get_free_register(dest->name);
        if (dest_reg != "") {
            if(src->name[0] != '\'')printf("\tmov %s, %s\n", dest_reg.c_str(), src->name.c_str());
            else printf("\tmov %s, %d\n", dest_reg.c_str(), (int)src->name[1]);
        }
        else {
            memman.assign_memory(dest->name);
            if(src->name[0] != '\'')printf("\tmov qword ptr [rbp%+lld], %s\n", memman.get_offset(dest->name), src->name.c_str());
            else printf("\tmov qword ptr [rbp%+lld], %d\n", memman.get_offset(dest->name), (int)src->name[1]);
        }
    }
    else {
        printf("\tmov %s, %s\n", dest_reg.c_str(), src->name.c_str());
    }
}

void generate_function_call(Quad* q) {
    int arg_reg_index = 0;
    string arg_registers[6] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};

    // Step 1: load all parameters into temp regs first
    vector<string> loaded_params;
    reverse(param_stack.begin(), param_stack.end());
    for (int i = 0; i < param_stack.size(); ++i) {
        string reg = load_operand(param_stack[i]);
        loaded_params.push_back(reg);
    }

    // Step 2: move into proper argument registers
    for (int i = 0; i < loaded_params.size(); ++i) {
        if (i < 6) {
            if (loaded_params[i] != arg_registers[i]) {
                printf("\tmov %s, %s\n", arg_registers[i].c_str(), loaded_params[i].c_str());
            }
            // else no need to mov if already correct
        }
        else {
            printf("// TODO: push stack arguments for >6 args\n");
        }
    }

    param_stack.clear();  // Clear after use

    // Step 3: Call the function
    printf("\tcall %s\n", q->arg1->name.c_str());

    // Step 4: Move return value if needed
    if (q->result != nullptr) {
        string dest_reg = regman.get_register_for_var(q->result->name);
        if (dest_reg == "") {
            dest_reg = regman.get_free_register(q->result->name);
        }
        if (dest_reg != "") {
            printf("\tmov %s, rax\n", dest_reg.c_str());
        }
        else {
            memman.assign_memory(q->result->name);
            printf("\tmov qword ptr [rbp%+lld], rax\n", memman.get_offset(q->result->name));
        }
    }
}

void bind_function_parameters(string func_name) {
    vector<string> params = function_parameters[func_name];
    string arg_registers[6] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};

    for (int i = 0; i < params.size(); ++i) {
        memman.assign_memory(params[i]);
        if (i < 6) {
            printf("\tmov qword ptr [rbp%+lld], %s\n", memman.get_offset(params[i]), arg_registers[i].c_str());
        }
        else {
            printf("// TODO: load >6 arguments from stack\n");
        }
    }
}

void generate_assembly() {
    printf(".intel_syntax noprefix\n");
    printf(".global _start\n");
    printf(".section .text\n");
    bool ismain = 0;
    bool inFunc = 0;
    for (auto &block : basic_blocks) {
        bool inbasic_block = 0;
        for (auto &[instr, line_no] : block.instructions) {
            
            if(!inbasic_block){
                printf("L%lld:\n", line_no);
                inbasic_block = 1;
            }

            // Insert label for every instruction (safe)

            Quad* q = dynamic_cast<Quad*>(instr);
            GOTO_* g = dynamic_cast<GOTO_*>(instr);
            RETURN* r = dynamic_cast<RETURN*>(instr);

            if (q != nullptr) {
                if(q->op == "funcLabel"){
                    memman.curr_offset = 0;
                    memman.addr_descr.clear();
                    memman.var_offset.clear();
                    regman.reg_to_var.clear();
                    regman = RegisterManager();
                    if(q->arg1->name == "main"){
                        ismain = 1;
                        printf("_start:\n");
                    }
                    else{
                        printf("%s:\n", q->arg1->name.c_str());
                    }
                    printf("\tpush rbp\n");
                    printf("\tmov rbp, rsp\n");
                
                    bind_function_parameters(q->arg1->name);
                    inFunc = 1;  
                }
                else if (q->op == "=" && q->arg1 != nullptr) {
                    if (isdigit(q->arg1->name[0]) || q->arg1->name[0] == '-') {
                        handle_immediate(q->arg1, q->result);
                        if (!inFunc) {
                            std::string result_name = q->result->name;
                            size_t pos = result_name.find('#');
                            if (pos != std::string::npos) {
                                result_name = result_name.substr(0, pos);
                            }
                            globl_var[result_name] = q->arg1->name;
                        }
                    }
                    else if(q->arg1->name[0] == '\''){
                        handle_immediate(q->arg1, q->result);
                        if (!inFunc) {
                            std::string result_name = q->result->name;
                            size_t pos = result_name.find('#');
                            if (pos != std::string::npos) {
                                result_name = result_name.substr(0, pos);
                            }
                            globl_var[result_name] = q->arg1->name;
                        }
                    }
                    else if (q->arg1->name[0] == '"') {
                        string raw_string = q->arg1->name;  // "\"sling\""
                        if (string_list.find(raw_string) == string_list.end()) {
                            string label = "str" + to_string(string_label_counter++);
                            string_list[raw_string] = label;
                        }
                        string label = string_list[raw_string];
                        if(!regman.is_free["rax"]){
                            store_result(new Address(regman.reg_to_var["rax"],VAR),"rax");  // Store in memory if no free register
                            regman.free_register("rax");
                        }
                        printf("\tlea rax, [%s]\n", label.c_str());
                        store_result(q->result, "rax");
                        if (!inFunc) {
                            std::string result_name = q->result->name;
                            size_t pos = result_name.find('#');
                            if (pos != std::string::npos) {
                                result_name = result_name.substr(0, pos);
                            }
                            globl_var[result_name] = label;
                        }
                        continue;
                    }
                    
                    else {
                        string src_reg = load_operand(q->arg1);
                        store_result(q->result, src_reg);
                    }
                }
                else if (q->op == "+" || q->op == "-" || q->op == "*" || q->op == "/") {
                    string reg1 = load_operand(q->arg1);
                    regman.in_use[reg1] = true;
                    string reg2 = load_operand(q->arg2);
                    regman.in_use[reg2] = true;
                    if (reg1 != "" && reg2 != "") {
                        string reg_res = perform_arithmetic(q->op, reg1, reg2);
                        if (q->op == "/") {
                            store_result(q->result, "rax");
                        } else {
                            store_result(q->result, reg_res);
                        }
                    }
                    regman.in_use[reg1] = false;
                    regman.in_use[reg2] = false;
                }
                else if (q->op == "&" || q->op == "|" || q->op == "^") {
                    string reg1 = load_operand(q->arg1);
                    regman.in_use[reg1] = true;
                    string reg2 = load_operand(q->arg2);
                    regman.in_use[reg2] = true;
                    if (reg1 != "" && reg2 != "") {
                        perform_bitwise(q->op, reg1, reg2);
                        store_result(q->result, reg1);
                    }
                    regman.in_use[reg1] = false;
                    regman.in_use[reg2] = false;
                }
                else if (q->op == "<" || q->op == "<=" || q->op == ">" || q->op == ">=" || q->op == "==" || q->op == "!=") {
                    string reg1 = load_operand(q->arg1);
                    regman.in_use[reg1] = true;
                    string reg2 = load_operand(q->arg2);
                    regman.in_use[reg2] = true;
                    if (reg1 != "" && reg2 != "") {
                        perform_comparison(q->op, reg1, reg2, q->result);
                    }
                    regman.in_use[reg1] = false;
                    regman.in_use[reg2] = false;
                }
                else if (q->op == "<<" || q->op == ">>") {
                    string reg1 = load_operand(q->arg1);
                    regman.in_use[reg1] = true;
                    string reg2 = load_operand(q->arg2);
                    regman.in_use[reg2] = true;
                    if (reg1 != "" && reg2 != "") {
                        string result_reg = perform_shift(q->op, reg1, reg2);
                        store_result(q->result, result_reg);
                    }
                    regman.in_use[reg1] = false;
                    regman.in_use[reg2] = false;
                }
                if (q->op == "PushParam") {
                    param_stack.push_back(q->arg1);
                }
                else if (q->op == "LCall") {
                    generate_function_call(q);
                }
                else if (q->op == "PopParams") {
                    // optional, nothing needed if using register arguments
                }  
                else if(q->op == "EndFunc"){
                    ismain = 0;
                    inFunc = 0;
                }              
            }
            else if (g != nullptr) {
                generate_goto(g, line_no); // handle jumps properly
            }
            else if (r != nullptr) {
                if (r->res) {
                    string reg = load_operand(r->res);
                    printf("\tmov rax, %s\n", reg.c_str());
                }
                if(ismain){
                    printf("\txor rdi, rdi\n");
                    printf("\tcall exit\n");
                }
                else{
                    printf("\tpop rbp\n");
                    printf("\tret\n");
                }
            }
        }
    }
    printf("\n\n");
    printf("print:\n");
    printf("\tpush rbp\n");
    printf("\tmov rbp, rsp\n");
    printf("\tmov rax, 1\n");
    printf("\tsyscall\n");
    printf("\tpop rbp\n");
    printf("\tret\n\n\n");

    printf("exit:\n");
    printf("\tpush rbp\n");
    printf("\tmov rbp, rsp\n");
    printf("\tmov rax, 60\n");
    printf("\tsyscall\n");
    printf("\tpop rbp\n");
    printf("\tret\n\n\n");

    printf(".section .rodata\n");
    for (const auto& [literal, label] : string_list) {
        string s = literal.substr(1, literal.size() - 2); // remove quotes
        printf("%s:\n .asciz \"%s\"\n", label.c_str(), s.c_str());
    }
    printf("\n\n");
    printf(".section .data\n");

    for (auto &sym : globalScope->table) {
        if(!sym.second.isFunction && globl_var.find(sym.first)!=globl_var.end()){
            if (isdigit(globl_var[sym.first][0]) || globl_var[sym.first][0] == '-'){
                printf("%s:\n .quad %s\n", sym.first.c_str(), globl_var[sym.first].c_str());
            }
            else if(globl_var[sym.first][0] == '\''){
                printf("%s:\n .byte %d\n", sym.first.c_str(), (int)globl_var[sym.first][1]);
            }
            else{
                printf("%s:\n .quad %s\n", sym.first.c_str(), globl_var[sym.first].c_str());
            }
        }
    }
    printf("\n\n");
    printf(".section .bss\n");

    for(auto &sym : globalScope->table){
        if(!sym.second.isFunction && globl_var.find(sym.first) == globl_var.end()){
            if(!sym.second.isPointer)printf(".lcomm %s, %d",sym.first.c_str(),sym.second.type->size);
            else printf(".lcomm %s, %d\n",sym.first.c_str(),8);
        }
    }

}


void print_next_use_info() {
    int bb_num = 0;
    for (auto &block : basic_blocks) {
        fprintf(tacfile,"\n====== Basic Block #%d (Next Use Info) ======\n", bb_num++);

        for (auto &annotated : block.annotated_instructions) {
            Quad* q = dynamic_cast<Quad*>(annotated.instr);
            GOTO_* g = dynamic_cast<GOTO_*>(annotated.instr);
            RETURN* r = dynamic_cast<RETURN*>(annotated.instr);

            if (q != nullptr) q->print(annotated.line_no);
            else if (g != nullptr) g->print(annotated.line_no);
            else if (r != nullptr) r->print(annotated.line_no);
            else printf("Unknown instruction\n");

            fprintf(tacfile,"  [Live Variables]: \n");
            for (auto &[var, info] : annotated.live_variables) {
                if (info.is_live)
                    fprintf(tacfile,"(%s next use at %lld) ", var.c_str(), info.next_use);
            }
            printf("\n");
        }

        fprintf(tacfile,"===========================\n");
    }
}


void print_basic_blocks() {
    int bb_num = 0;
    for (auto &block : basic_blocks) {
        fprintf(tacfile,"\n====== Basic Block #%d ======\n", bb_num);
        bb_num++;
        for (auto instr : block.instructions) {
            Quad* q = dynamic_cast<Quad*>(instr.first);
            GOTO_* g = dynamic_cast<GOTO_*>(instr.first);
            RETURN* r = dynamic_cast<RETURN*>(instr.first);

            if (q != nullptr) {
                q->print(instr.second);
            }
            else if (g != nullptr) {
                g->print(instr.second);    
            }
            else if (r != nullptr) {
               r->print(instr.second);
            }
            else{
                cout << "Unknown instruction type\n";
            }
        }
        fprintf(tacfile,"\nSuccessors: ");
        for (int s : block.successors) fprintf(tacfile,"%d ", s);
        fprintf(tacfile,"\nPredecessors: ");
        for (int p : block.predecessors) fprintf(tacfile,"%d ", p);

        fprintf(tacfile,"===========================\n");
    }
}
