#ifndef TAC_H
#define TAC_H
#include<vector>
#include<string>
#include "ast.h"


class ThreeAC{
    public:

};

class Quad : public ThreeAC{
    public:
        string op;
        Address* arg1;
        Address* arg2;
        Address* result;
        Quad();

};
void Quad_print(Quad* q);





extern int label_count;
extern int instruction_count;
extern int temp_count;

Label* create_new_label();
Address* create_new_temp_variable();

GOTO_* makeGOTO1();
GOTO_* makeGOTO2(Label* l);
GOTO_* makeGOTO3(Address* l,bool cond);

void merge_list(vector<GOTO_*> &a, vector<GOTO_*> &b);
void backpatch(vector<GOTO_*> &a, Label* b);

void emit(string op, Address* arg1, Address* arg2, Address* result);

#endif