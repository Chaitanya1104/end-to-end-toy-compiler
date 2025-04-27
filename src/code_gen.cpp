#include "code_gen.h"
#include <set>
#include <vector>

vector<BasicBlock> basic_blocks;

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
