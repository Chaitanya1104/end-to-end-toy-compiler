#ifndef CODE_GEN_H
#define CODE_GEN_H
#include <cstdio>
#include "3ac.h"
#include "symtab.h"
#include <set>
#include <map>
#include <vector>

struct LiveInfo {
    bool is_live;
    long long int next_use;
};

struct AnnotatedInstruction {
    _3ac* instr;
    long long int line_no;
    map<string, LiveInfo> live_variables;
};
// extern vector<vector<pair<_3ac *, long long int>>> basic_blocks;
struct BasicBlock {
    vector<pair<_3ac *, long long int>> instructions;   // The instructions in this block
    vector<int> successors;    // Indices of successor blocks
    vector<int> predecessors;  // Indices of predecessor blocks
    vector<AnnotatedInstruction> annotated_instructions;
};

class RegisterManager {
    public:
        // 64-bit general purpose registers (caller saved)
        vector<string> registers = {"r10", "r11", "r8", "r9", "rsi", "rdi", "rcx", "rdx", "rax"};
        map<string, bool> is_free;
        map<string, string> reg_to_var;
        map<string,bool> in_use;
    
        RegisterManager() {
            for (auto &reg : registers) {
                is_free[reg] = true;
                in_use[reg] = false;
            }
        }
    
        // Get a free register
        string get_free_register(string var_name) {
            for (auto &reg : registers) {
                if (is_free[reg]) {
                    is_free[reg] = false;
                    reg_to_var[reg] = var_name;
                    return reg;
                }
            }
            // No free register — later can implement spilling
            return "";
        }
    
        // Free a register
        void free_register(string reg_name) {
            is_free[reg_name] = true;
            reg_to_var.erase(reg_name);
        }
    
        // Find if a variable is already in a register
        string get_register_for_var(string var_name) {
            for (auto &pair : reg_to_var) {
                if (pair.second == var_name) {
                    return pair.first;
                }
            }
            return "";
        }
};

class MemoryManager {
    public:
        map<string, long long int> var_offset;  // variable name → memory offset
        long long int curr_offset = 0;  // stack grows negatively
        map<string,vector<string>> addr_descr;
        MemoryManager() {
            curr_offset = 0;
        }
    
        void assign_memory(string var_name) {
            if (var_offset.find(var_name) == var_offset.end()) {
                curr_offset -= 8; // 8 bytes for 64-bit architecture
                var_offset[var_name] = curr_offset;
                // addr_descr[var_name].push_back(to_string(curr_offset));
            }
        }
    
        long long int get_offset(string var_name) {
            if (var_offset.find(var_name) != var_offset.end()) {
                return var_offset[var_name];
            }
            return 0;  // should not happen
        }
};
    
extern map<string, string> string_list;
extern int string_label_counter;
extern RegisterManager regman;
extern MemoryManager memman;
extern vector<BasicBlock> basic_blocks;
extern vector<Address*> param_stack;
extern map<string, vector<string>> function_parameters;
int find_block_containing(long long int line_no); 
void build_basic_blocks();
void compute_next_use();
void generate_assembly();
void print_next_use_info();
void print_basic_blocks(); 
#endif