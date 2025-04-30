#ifndef GENERATE_3AC_H
#define GENERATE_3AC_H

#include "3ac.h"
#include <iostream>
#include <string>
#include <vector>
#include<map>
#include <stack>

extern map<string,long long int> label_iden;
extern map<string,vector<GOTO_*> > goto_iden;
extern stack<Address*> switchExprStack;    
struct SwitchCase {
    Address* value; 
    long long int body_label;   
};        
extern stack<vector<SwitchCase>*> switchCaseStack;
extern stack<vector<GOTO_*>*> switchBreaks;   
extern stack<vector<GOTO_ *>*> breakStack;
extern stack<vector<GOTO_ *>*> continueStack;

Node* performpostfixop(Node* op,Node* var,Node* result);
Node* performprefixop(Node* op, Node* var, Node* result);
Node* performPointerOp(Node* op,Node* arg,Node*result);
Node* performarthimaticop(Node* op,Node* var1,Node* var2,Node* result);
Node* performassignment(Node* op, Node* left,  Node* right);
Node* performrelop(Node* op, Node* var1, Node* var2, Node* result);
Node* performlogicalop(Node* op, Node* var1, Node* var2, Node* result);
Node* perform_if(Node* condition,GOTO_* g1,long long int l1,Node* s1,GOTO_* g2,long long int l2,Node* s2, Node* result);
Node* performArrayAccess(Node* var, Node* index, Node* result);
Node* perform_block_item_list(Node* block_item_list,Node* block_item, Node* result);
Node* perform_block_item(Node* block_item, Node* result);
void perform_switch(long long int l1); 
void perform_label_case(Node* c1,long long int l1);
Node* perform_label_default(long long int l1,Node* s1, Node* result);
Node* perform_label_identifier(Node* id,long long int l1,Node* s1, Node* result);
Node* perform_while(long long int l1, Node* condition, GOTO_* g1, long long int l2, Node* s1, Node* result, long long int l3);
Node* perform_do_while(long long int l1,Node* s1,long long int l2,Node* condition,GOTO_* q1,Node* result,long long int l3);
Node* perform_for_( Node * ex1, long long int l1, Node * condition, GOTO_ * g1, long long int l2, Node * ex2, GOTO_ * g2 , long long int l3, Node* s1, Node* result, long long int l4);
Node* perform_for(Node* ex1,long long int l1,Node* condition,long long int l2,Node* s1,Node* result, long long int l3);
Node* perform_expression(Node* expression, Node* result);
Node* perform_goto(Node* id,Node* result);
Node* perform_jump(Node* jump,Node* result, long long int l1,bool inSwitch);
Node* perform_return(Node* id, Node* result);
Node* perform_func_call(Node* func_name, vector<pair<string,Type*>> arguments, Node* result);
Node* perform_func_call_(Node* func_name,Node* result);
Node* perform_print_func(Node* func_name, Node* arguments, Node* result);

#endif