#include "3ac.h"


int label_count = 1;
int instruction_count = 1;
int temp_count = 1;

Address:: Address(string n, variable t) : name(n), type(t) {};

Quad::Quad(): op(""), arg1(nullptr), arg2(nullptr), result(nullptr) {};

void Quad_print(Quad *q){
	if ( q->arg2 != nullptr ) {
         fprintf(tacfile, "%s = %s %s %s\n", q->result->name.c_str(), q->arg1->name.c_str(), q->op.c_str(), q->arg2->name.c_str());
        // cout  << q->result->name << " = " << q->arg1->name << " " << q->op << " " << q->arg2->name <<endl;
        }
    else if ( q->op == "()" ) {
         fprintf(tacfile, "%s = (%s)\n", q->result->name.c_str(), q->arg1->name.c_str());
        // cout << q->result->name << " = " <<  "(" << q->arg1->name << ")" <<endl;
        } 
    else if ( q->op == "()s" ) {
        fprintf(tacfile, "(%s) = %s\n", q->result->name.c_str(), q->arg1->name.c_str());
        // cout << "(" << q->result->name << ")" << " = " << q->arg1->name <<endl ;
        }
    else if ( q->op == "=" ) {
        fprintf(tacfile, "%s = %s\n", q->result->name.c_str(), q->arg1->name.c_str());
        // cout <<  q->result->name  << " = " << q->arg1->name <<endl;
        } 
    else {
        fprintf(tacfile, "%s = %s %s\n", q->result->name.c_str(), q->op.c_str(), q->arg1->name.c_str());
        // cout << q->result->name << " = " << q->op << " " << q->arg1->name <<endl;
        }
}

Label::Label(string n) : label(n) {};

Label* create_new_label(){
    return new Label("L" + std::to_string(label_count++));
}

Address* create_new_temp_variable(){
    return new Address("T" + std::to_string(temp_count++), TEMP);
}

void emit(string op, Address* arg1, Address* arg2, Address* result){
    Quad* q = new Quad();
    q->op = op;
    q->arg1 = arg1;
    q->arg2 = arg2;
    q->result = result;
    // instruction_count++;
    Quad_print(q);
}

GOTO_::GOTO_() : res(nullptr), condition(false) {};

GOTO_* makeGOTO1(){
    GOTO_* g = new GOTO_();
    return g;
}

GOTO_* makeGOTO2(Label* l){
    GOTO_* g = new GOTO_();
    g->label = l;
    return g;
}

GOTO_* makeGOTO3(Address* l,bool cond){
    GOTO_* g = new GOTO_();
    g->res = l;
    g->condition = cond;
    return g;
}

void merge_list(vector<GOTO_*> &a, vector<GOTO_*> &b){
    a.insert(a.end(), b.begin(), b.end());
}

void backpatch(vector<GOTO_*> &a, Label* b){
    for (auto *gotoItem : a) {
        gotoItem->label = b;
    }
}
