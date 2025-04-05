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

class Label : public ThreeAC{
    public:
        string label;
        Label(string n);
};

extern int label_count;
extern int instruction_count;
extern int temp_count;

Label* create_new_label();
Address* create_new_temp_variable();


void emit(string op, Address* arg1, Address* arg2, Address* result);

#endif