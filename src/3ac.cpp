#include "3ac.h"

int label_count = 1;
long long int instruction_count = 1;
int temp_count = 1;
vector<pair<_3ac *, long long int>> tac_code = {};

Address::Address(string n, variable t) : name(n), type(t) {};

Quad::Quad() : op(""), arg1(nullptr), arg2(nullptr), result(nullptr) {};

void Quad_print(Quad *q, long long int line_no)
{   
    // cout<<q->op<<endl;
    if (q->arg2 != nullptr)
    {
        fprintf(tacfile, "%lld \t%s = %s %s %s\n", line_no, q->result->name.c_str(), q->arg1->name.c_str(), q->op.c_str(), q->arg2->name.c_str());

        // cout  << q->result->name << " = " << q->arg1->name << " " << q->op << " " << q->arg2->name <<endl;
    }
    else if (q->op == "()")
    {
        fprintf(tacfile, "%lld \t%s = (%s)\n", line_no, q->result->name.c_str(), q->arg1->name.c_str());

        // cout << q->result->name << " = " <<  "(" << q->arg1->name << ")" <<endl;
    }
    else if (q->op == "()s")
    {
        fprintf(tacfile, "%lld \t(%s) = %s\n", line_no, q->result->name.c_str(), q->arg1->name.c_str());

        // cout << "(" << q->result->name << ")" << " = " << q->arg1->name <<endl ;
    }
    else if (q->op == "=")
    {
        fprintf(tacfile, "%lld \t%s = %s\n", line_no, q->result->name.c_str(), q->arg1->name.c_str());
        // cout<<"hello\n";
        // cout <<  q->result->name  << " = " << q->arg1->name <<endl;
    }
    else if(q->op == "LCall"){
        if(q->result == nullptr){
            fprintf(tacfile,"%lld \tLCall %s\n", line_no,q->arg1->name.c_str());
        }
        else{
            fprintf(tacfile,"%lld \t%s = LCall %s\n",line_no,q->result->name.c_str(),q->arg1->name.c_str());
        }
    }
    else if(q->op == "PushParam"){
        fprintf(tacfile,"%lld \tPushParam %s\n",line_no,q->arg1->name.c_str());
    }
    else if(q->op == "PopParams"){
        //cout<<"hello\n";
        fprintf(tacfile,"%lld \tPopParams %s\n",line_no,q->arg1->name.c_str());
    }
    else if(q->op == "funcLabel"){
        fprintf(tacfile,"%lld %s:\n",line_no,q->arg1->name.c_str());
    }
    else if(q->op == "EndFunc"){
        fprintf(tacfile,"%lld \tEndFunc\n",line_no);
    } 
    else
    {
        fprintf(tacfile, "%lld \t%s = %s %s\n", line_no, q->result->name.c_str(), q->op.c_str(), q->arg1->name.c_str());

        // cout << q->result->name << " = " << q->op << " " << q->arg1->name <<endl;
    }
}

// Label::Label(string n) : label(n) {};

// void emit_label(Label* l) {
//     Label_3AC* label3ac = new Label_3AC(l);
//     tac_code.push_back(label3ac);
// }

// Label* create_new_label(){
//     Label* l= new Label("L" + std::to_string(label_count++));
//     emit_label(l);
//     return l;
// }

Address *create_new_temp_variable()
{
    return new Address("T" + std::to_string(temp_count++), TEMP);
}

void emit(string op, Address *arg1, Address *arg2, Address *result)
{
    Quad *q = new Quad();
    q->op = op;
    q->arg1 = arg1;
    q->arg2 = arg2;
    q->result = result;
    // instruction_count++;
    // Quad_print(q);
    tac_code.push_back({q, instruction_count});
    instruction_count++;
}

void Quad::print(long long int line_no)
{   
    // cout<<"hey\n";
    Quad_print(this, line_no);
}

void GOTO_::print(long long int line_no)
{
    if (instr_no == 0)
    {
        fprintf(tacfile, "%lld \tgoto \n",line_no);
        return;
    } // Safety check

    // if(res->name == "BeginFunc"){
    //     fprintf(tacfile, "%lld \tBeginFunc %lld\n", line_no, instr_no);
    //     return;
    // }
    if (res == nullptr)
    {
        // Unconditional jump
        fprintf(tacfile, "%lld \tgoto %lld\n", line_no, instr_no);
    }
    else
    {
        // Conditional jump
        if (condition)
        {
            fprintf(tacfile, "%lld \tifTrue %s goto %lld\n", line_no, res->name.c_str(), instr_no);
        }
        else
        {
            fprintf(tacfile, "%lld \tifFalse %s goto %lld\n", line_no, res->name.c_str(), instr_no);
        }
    }
}

GOTO_ *makeGOTO1()
{
    GOTO_ *g = new GOTO_();
    tac_code.push_back({g, instruction_count});
    instruction_count++;
    return g;
}

GOTO_ *makeGOTO2(long long int l)
{
    GOTO_ *g = new GOTO_();
    g->instr_no = l;
    tac_code.push_back({g, instruction_count});
    instruction_count++;
    return g;
}

GOTO_ *makeGOTO3(Address *l, bool cond)
{
    GOTO_ *g = new GOTO_();
    g->res = l;
    g->condition = cond;
    tac_code.push_back({g, instruction_count});
    instruction_count++;
    return g;
}

GOTO_ *makeGOTO4(Address *l)
{
    GOTO_ *g = new GOTO_();
    g->res = l;
    tac_code.push_back({g, instruction_count});
    instruction_count++;
    return g;
}

RETURN::RETURN() : res(nullptr) {};

RETURN *makeRETURN(Address *r)
{
    RETURN *ret = new RETURN();
    ret->res = r;
    tac_code.push_back({ret, instruction_count});
    instruction_count++;
    return ret;
}

void RETURN::print(long long int line_no)
{
    if (res == nullptr)
    {
        fprintf(tacfile, "%lld \treturn\n", line_no);
        // instruction_count++;
    }
    else
    {
        fprintf(tacfile, "%lld \treturn %s\n", line_no, res->name.c_str());
        // instruction_count++;
    }
}

// void Label_3AC::print() {
//     if(label != nullptr)fprintf(tacfile, "%lld %s:\n", instruction_count, label->label.c_str());
// }

void merge_list(vector<GOTO_ *> &a, vector<GOTO_ *> &b)
{
    a.insert(a.end(), b.begin(), b.end());
}

void backpatch(vector<GOTO_ *> &a, long long int b)
{
    if (b == 0)
    {
        return;
    }
    for (auto *gotoItem : a)
    {
        gotoItem->instr_no = b;
    }
    return;
}

void print_TAC()
{   
    // cout<<"printtac1\n";
    for (auto instr : tac_code)
    {
        instr.first->print(instr.second);
        // cout<<"printtac\n";
    }
    temp_count = 1;
}