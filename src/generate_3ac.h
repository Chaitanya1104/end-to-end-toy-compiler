#ifndef GENERATE_3AC_H
#define GENERATE_3AC_H

#include "3ac.h"
#include <iostream>
#include <string>
#include <vector>
#include<map>

extern map<string,Label *> label_iden;
extern map<string,vector<GOTO_*> > goto_iden;
extern map<string, Label *> switch_label;
extern Type* switch_type;
extern Label * switch_temp;

Node* performpostfixop(Node* op,Node* var,Node* result);
Node* performprefixop(Node* op, Node* var, Node* result);
Node* performarthimaticop(Node* op,Node* var1,Node* var2,Node* result);
Node* performassignment(Node* op, Node* left,  Node* right);
Node* performrelop(Node* op, Node* var1, Node* var2, Node* result);
Node* performlogicalop(Node* op, Node* var1, Node* var2, Node* result);
Node* perform_if(Node* condition,GOTO_* g1,Label* l1,Node* s1,GOTO_* g2,Label* l2,Node* s2, Node* result);
Node* performArrayAccess(Node* var, Node* index, Node* result);
Node* perform_block_item_list(Node* block_item_list,Node* block_item, Node* result);
Node* perform_block_item(Node* block_item, Node* result);
Node* perform_switch( GOTO_* g1,Node* condition,Node* s1, GOTO_* g2, Node* result); 
Node* perform_label_case(Node* c1,Label*l1,Node*s1, Node* result);
Node* perform_label_default(Label* l1,Node* s1, Node* result);
Node* perform_label_identifier(Node* id,Label* l1,Node* s1, Node* result);
Node* perform_while(Label* l1, Node* condition, GOTO_* g1, Label* l2, Node* s1, Node* result);
Node* perform_do_while(Label* l1,Node* s1,Label* l2,Node* condition,GOTO_* q1,Node* result);
Node* perform_for_( Node * ex1, Label * l1, Node * condition, GOTO_ * g1, Label * l2, Node * ex2, GOTO_ * g2 , Label * l3, Node* s1, Node* result);
Node* perform_for(Node* ex1,Label* l1,Node* condition,Label* l2,Node* s1,Node* result);
Node* perform_expression(Node* expression, Node* result);
Node* perform_goto(Node* id,Node* result);
Node* perform_jump(Node* jump,Node* result);
Node* perform_return(Node* id, Node* result);


#endif