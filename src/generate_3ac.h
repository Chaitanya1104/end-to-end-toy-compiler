#ifndef GENERATE_3AC_H
#define GENERATE_3AC_H

#include "3ac.h"
#include <iostream>
#include <string>
#include <vector>

Node* performpostfixop(Node* op,Node* var,Node* result);
Node* performprefixop(Node* op, Node* var, Node* result);
Node* performarthimaticop(Node* op,Node* var1,Node* var2,Node* result);
Node* performassignment(Node* op, Node* left,  Node* right);
Node* performrelop(Node* op, Node* var1, Node* var2, Node* result);
Node* performlogicalop(Node* op, Node* var1, Node* var2, Node* result) ;

#endif