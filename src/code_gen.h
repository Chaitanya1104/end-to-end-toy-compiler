#ifndef CODE_GEN_H
#define CODE_GEN_H
#include <cstdio>
#include "3ac.h"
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

extern vector<BasicBlock> basic_blocks;
int find_block_containing(long long int line_no); 
void build_basic_blocks();
void compute_next_use();
void print_next_use_info();
void print_basic_blocks(); 
#endif