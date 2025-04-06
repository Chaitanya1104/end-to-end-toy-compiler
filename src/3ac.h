#ifndef TAC_H
#define TAC_H
#include<vector>
#include<string>
#include "ast.h"

class Quad : public _3ac{
    public:
        string op;
        Address* arg1;
        Address* arg2;
        Address* result;
        Quad();
        void print(long long int line_no) override;

};
// class Label_3AC : public _3ac {
//     public:
//         Label* label;
//         Label_3AC(Label* l) : label(l) {}
//         void print(long long int line_no) override;
// };

// void emit_label(Label* l);
void Quad_print(Quad* q);

extern int label_count;
extern long long int instruction_count;
extern int temp_count;
extern vector<pair<_3ac*,long long int>> tac_code;

template <typename T>
Address * new_3const(T val) {
	return new Address(std::to_string(val), constant);
}

class RETURN : public _3ac{
    public:
        Address* res;
        RETURN();
        void print(long long int line_no) override;
};
RETURN * makeRETURN(Address* r);
// Label* create_new_label();
Address* create_new_temp_variable();
GOTO_* makeGOTO1();
GOTO_* makeGOTO2(long long int l);
GOTO_* makeGOTO3(Address* l,bool cond);
// void label_print(Label* label);

void merge_list(vector<GOTO_*> &a, vector<GOTO_*> &b);
void backpatch(vector<GOTO_*> &a, long long int b);

void emit(string op, Address* arg1, Address* arg2, Address* result);

void print_TAC();
#endif