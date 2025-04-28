#include "code_gen.h"

vector<BasicBlock> basic_blocks;
RegisterManager regman;
MemoryManager memman;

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
        } else {
            // Variable from memory
            memman.assign_memory(addr->name);
            printf("\tmov %s, qword ptr [rbp%+lld]\n", reg.c_str(), memman.get_offset(addr->name));
        }
        return reg;
    }

    printf("// No free register! Spilling needed!\n");
    return "";
}


void perform_arithmetic(string op, string dest_reg, string src_reg) {
    if (op == "+") {
        printf("\tadd %s, %s\n", dest_reg.c_str(), src_reg.c_str());
    }
    else if (op == "-") {
        printf("\tsub %s, %s\n", dest_reg.c_str(), src_reg.c_str());
    }
    else if (op == "*") {
        printf("\timul %s, %s\n", dest_reg.c_str(), src_reg.c_str());
    }
    else if (op == "/") {
        if (dest_reg != "rax") {
            printf("\tmov rax, %s\n", dest_reg.c_str());
        }
        printf("\tcqo\n");  // Sign extend rax into rdx:rax
        printf("\tidiv %s\n", src_reg.c_str());
        // rax contains the result
    }
}


void store_result(Address* result, string from_reg) {
    if (!result) return;

    string res_reg = regman.get_register_for_var(result->name);
    if (res_reg == "") {
        res_reg = regman.get_free_register(result->name);
        if (res_reg != "") {
            printf("\tmov %s, %s\n", res_reg.c_str(), from_reg.c_str());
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

void handle_immediate(Address* src, Address* dest) {
    if (!src || !dest) return;

    if (!isdigit(src->name[0]) && src->name[0] != '-') {
        printf("// Error: Not an immediate value\n");
        return;
    }

    string dest_reg = regman.get_register_for_var(dest->name);
    if (dest_reg == "") {
        dest_reg = regman.get_free_register(dest->name);
        if (dest_reg != "") {
            printf("\tmov %s, %s\n", dest_reg.c_str(), src->name.c_str());
        }
        else {
            memman.assign_memory(dest->name);
            printf("\tmov qword ptr [rbp%+lld], %s\n", memman.get_offset(dest->name), src->name.c_str());
        }
    }
    else {
        printf("\tmov %s, %s\n", dest_reg.c_str(), src->name.c_str());
    }
}


void generate_assembly() {
    for (auto &block : basic_blocks) {
        for (auto &[instr, line_no] : block.instructions) {
            Quad* q = dynamic_cast<Quad*>(instr);
            if (q != nullptr) {
                if (q->op == "=" && q->arg1 != nullptr) {
                    if (isdigit(q->arg1->name[0]) || q->arg1->name[0] == '-') {
                        handle_immediate(q->arg1, q->result);
                    }
                    else {
                        string src_reg = load_operand(q->arg1);
                        store_result(q->result, src_reg);
                    }
                }
                else if (q->op == "+" || q->op == "-" || q->op == "*" || q->op == "/") {
                    string reg1 = load_operand(q->arg1);
                    string reg2 = load_operand(q->arg2);
                    if (reg1 != "" && reg2 != "") {
                        perform_arithmetic(q->op, reg1, reg2);
                        if (q->op == "/") {
                            store_result(q->result, "rax");
                        } else {
                            store_result(q->result, reg1);
                        }
                    }
                }
            }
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
