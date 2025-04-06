#include "3ac.h"
#include <iostream>
#include <string>
#include <vector>
#include "generate_3ac.h"

Node* performpostfixop(Node* op,Node* var,Node* result){
    if (var == nullptr || var->res == nullptr) {
        std::cerr << "Error: Null variable in postfix operation.\n";
        return result;
    }

    // Constants can't be incremented/decremented
    if (var->res->type == constant) {
        std::cerr << "Error: Cannot apply postfix " << op->nodeType << " to a constant.\n";
        return result;
    }

    // Step 1: Save original value into temp for result
    Address* temp = create_new_temp_variable();
    emit("=", var->res, nullptr, temp);
    result->res = temp;

    // Step 2: Prepare increment/decrement
    Address* one = new Address("1", constant); // Constant 1
    Address* temp2 = create_new_temp_variable(); // Will hold var + 1 or var - 1

    // Choose operation
    string arithmeticOp = (op->nodeType == "INC_OP") ? "+" : "-";
    emit(arithmeticOp, var->res, one, temp2); // temp2 = var + 1 / var - 1

    // Step 3: Assign back to var
    // Special care if var is memory (like an array element)
    if (var->res->type == MEM || var->res->type == VAR || var->res->type == TEMP) {
        emit("=", temp2, nullptr, var->res); // var = temp2
    } else {
        std::cerr << "Error: Invalid lvalue in postfix operation.\n";
    }

    return result;
} 


Node* performprefixop(Node* op, Node* var, Node* result) {
    if (var == nullptr || var->res == nullptr) {
        std::cerr << "Error: Null variable in prefix operation.\n";
        return result;
    }

    // Step 0: Disallow constant
    if (var->res->type == constant) {
        std::cerr << "Error: Cannot apply prefix " << op->nodeType << " to a constant.\n";
        return result;
    }

    // Step 1: Create constant 1 (you could also pool this)
    Address* one = new Address("1", constant);

    // Step 2: Perform the arithmetic
    Address* temp1 = create_new_temp_variable(); // temp1 = var + 1 or var - 1
    string arithmeticOp = (op->nodeType == "INC_OP") ? "+" : "-";
    emit(arithmeticOp, var->res, one, temp1);

    // Step 3: Assign updated value back to variable
    if (var->res->type == VAR || var->res->type == TEMP || var->res->type == MEM) {
        emit("=", temp1, nullptr, var->res); // var = temp1
    } else {
        std::cerr << "Error: Invalid lvalue in prefix operation.\n";
        return result;
    }

    // Step 4: Result of expression is updated value
    result->res = var->res;

    return result;
}

Node* performarthimaticop(Node* op,Node* var1,Node* var2,Node* result){
    if (var1 == nullptr || var2 == nullptr) {
        std::cerr << "Error: Null variable in multiplicative operation.\n";
        return result;
    }

    // Step 1: Create a temporary variable to hold the result
    Address* temp = create_new_temp_variable();
    emit(op->value, var1->res, var2->res, temp); // temp = var1 op var2

    // Step 2: Assign the result to the result node
    result->res = temp;

    return result;
}

Node* performrelop(Node* op, Node* var1, Node* var2, Node* result) {
    if (!var1 || !var2) {
        std::cerr << "Error: Null operand in relational operation.\n";
        return result;
    }

    Address* temp = create_new_temp_variable();
    emit(op->value, var1->res, var2->res, temp);  // Example: T1 = a < b
    result->res = temp;

    return result;
}

Node* performassignment(Node* op,Node* left, Node* right){
    if (left == nullptr || left->res == nullptr || right == nullptr || right->res == nullptr) {
        // cerr << left->value << " " << right->value << "\n"; 
        cerr << "Error: Null operand in assignment.\n";
        return left;
    }
    if (left->res->type != VAR && left->res->type != TEMP && left->res->type != MEM) {
        cerr << "Error: Left operand must be an lvalue in assignment.\n";
        return left;
    }

    if (op->nodeType == "=") {
        emit("=", right->res, nullptr, left->res);  // a = b
    } else {
        Address* temp = create_new_temp_variable();
        if (op->nodeType == "MUL_ASSIGN") {
            emit("*", left->res, right->res, temp);  // T1 = a * b
        } else if (op->nodeType == "DIV_ASSIGN") {
            emit("/", left->res, right->res, temp);
        } else if (op->nodeType == "MOD_ASSIGN") {
            emit("%", left->res, right->res, temp);
        } else if (op->nodeType == "ADD_ASSIGN") {
            emit("+", left->res, right->res, temp);
        } else if (op->nodeType == "SUB_ASSIGN") {
            emit("-", left->res, right->res, temp);
        } else if (op->nodeType == "LEFT_ASSIGN") {
            emit("<<", left->res, right->res, temp);
        } else if (op->nodeType == "RIGHT_ASSIGN") {
            emit(">>", left->res, right->res, temp);
        } else if (op->nodeType == "AND_ASSIGN") {
            emit("&", left->res, right->res, temp);
        } else if (op->nodeType == "XOR_ASSIGN") {
            emit("^", left->res, right->res, temp);
        } else if (op->nodeType == "OR_ASSIGN") {
            emit("|", left->res, right->res, temp);
        } else {
            cerr << "Error: Unknown assignment operator " << op->nodeType << "\n";
            return left;
        }
        emit("=", temp, nullptr, left->res);  // a = T1
    }
    return left;
}

Node* performlogicalop(Node* op, Node* var1, Node* var2, Node* result) {
    if (var1 == nullptr || var2 == nullptr) {
        std::cerr << "Error: Null variable in logical operation.\n";
        return result;
    }

    if(op->nodeType == "AND_OP"){
        merge_list(result->truelist,var2->truelist);
        merge_list(result->falselist,var1->falselist);
        merge_list(result->falselist,var2->falselist);
        return result;
    }
    else if(op->nodeType == "OR_OP"){
        merge_list(result->truelist,var1->truelist);
        merge_list(result->truelist,var2->truelist);
        merge_list(result->falselist,var2->falselist);
        return result;
    }
    return result;
}


Node* performArrayAccess(Node* var, Node* index, Node* result) {
    if (var == nullptr || index == nullptr) {
        std::cerr << "Error: Null variable or index in array access.\n";
        return result;
    }

    // Step 1: Create a temporary variable for the address
    Address* temp = create_new_temp_variable();

    // Step 2: Calculate the address of the array element
    emit("*", index->res, new Address("4", constant), temp); // Assuming int size is 4 bytes, T1 = i * size
    emit("+", var->res, temp, temp); // temp = base_address + offset,                         

    // Step 3: Assign the address to the result node
    result->res = temp;

    return result;
}