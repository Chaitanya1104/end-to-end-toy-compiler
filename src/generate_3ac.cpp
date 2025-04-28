#include "3ac.h"
#include <iostream>
#include <string>
#include <vector>
#include "assert.h"
#include "generate_3ac.h"
#include "symtab.h"


map<string, long long int> label_iden;
map<string,vector<GOTO_*> > goto_iden;
stack<vector<SwitchCase>*> switchCaseStack;
stack<Address*> switchExprStack;            
stack<vector<GOTO_*>*> switchBreaks;   
stack<vector<GOTO_ *>*> breakStack;
stack<vector<GOTO_ *>*> continueStack;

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
    currentScope->insertTempSymbol(temp->name, var->dataType, 0, 0,currentOffset); // Insert temp into symbol table
    currentOffset -= 4;
    // Step 2: Prepare increment/decrement
    Address* one = new Address("1", constant); // Constant 1
    Address* temp2 = create_new_temp_variable(); // Will hold var + 1 or var - 1
    currentScope->insertTempSymbol(temp2->name, var->dataType, 0, 0,currentOffset);
    currentOffset -= 4;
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
    currentScope->insertTempSymbol(temp1->name, var->dataType, 0, 0,currentOffset);
    currentOffset -= 4;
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

Node* performPointerOp(Node* op,Node* arg,Node*result){
    
    Address* temp = create_new_temp_variable();

    if (op->value == "*") {
        // Dereference operation: result = *arg
        emit("*", arg->res, nullptr, temp);
    } else if (op->value == "&") {
        // Address-of operation: result = &arg
        emit("&", arg->res, nullptr, temp);
    }
    result->res=temp;
    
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
    currentScope->insertTempSymbol(temp->name, var1->dataType, 0, 0,currentOffset);//check type cast
    currentOffset -= 4;
    // Step 2: Assign the result to the result node
    result->res = temp;

    return result;
}

Node* performrelop(Node* op, Node* lhs, Node* rhs, Node* parent) {
    Address* cond = create_new_temp_variable();
    currentScope->insertTempSymbol(cond->name, new Type(TypeKind::Primitive, "bool", 1), 0, 0,currentOffset);
    currentOffset -= 4;
    // Generate comparison: T = a < b
    emit(op->value, lhs->res, rhs->res, cond);
    //instruction_count++; // Important!

    parent->res = cond;

    // Now emit conditional jumps
    // GOTO_* gtrue = makeGOTO3(cond, true);
    // GOTO_* gfalse = makeGOTO3(cond, false);

    // parent->truelist.push_back(gtrue);
    // parent->falselist.push_back(gfalse);

    return parent;
}

Node* performassignment(Node* op,Node* left, Node* right) {
    
    Node* result = new Node("init_declarator", "", 0);
    result->addChild(left);
    result->addChild(op);
    result->addChild(right);
    result->res = nullptr;
    if (left == nullptr || left->res == nullptr || right == nullptr || right->res == nullptr) {
        //  cerr << left->value << " " << right->value << "\n"; 
        cerr << "Error: Null operand in assignment.\n";
        return result;
    }
    if (left->res->type != VAR && left->res->type != TEMP && left->res->type != MEM) {
        cerr << "Error: Left operand must be an lvalue in assignment.\n";
        return result;
    }
    
    if (op->nodeType == "=") {
        
        emit("=", right->res, nullptr, left->res);
        // cout<<left->res->name<<endl;
          // a = b
    } else {
        Address* temp = create_new_temp_variable();
        currentScope->insertTempSymbol(temp->name, left->dataType, 0, 0,currentOffset);//check type cast
        currentOffset -= 4;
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
            return result;
        }
        emit("=", temp, nullptr, left->res);  // a = T1
    }
    return result;
}

Node* performlogicalop(Node* op, Node* var1, Node* var2, Node* result) {
    if (var1 == nullptr || var2 == nullptr) {
        std::cerr << "Error: Null variable in logical operation.\n";
        return result;
    }
    Address* temp = create_new_temp_variable();
    currentScope->insertTempSymbol(temp->name, new Type(TypeKind::Primitive, "bool", 1), 0, 0,currentOffset);
    currentOffset -= 4;
    if(op->nodeType == "AND_OP"){
        emit("&&",var1->res,var2->res,temp);
        merge_list(result->truelist,var2->truelist);
        merge_list(result->falselist,var1->falselist);
        merge_list(result->falselist,var2->falselist);
        result->res=temp;
        return result;
    }
    else if(op->nodeType == "OR_OP"){
        emit("||",var1->res,var2->res,temp);
        merge_list(result->truelist,var1->truelist);
        merge_list(result->truelist,var2->truelist);
        merge_list(result->falselist,var2->falselist);
        result->res=temp;
        return result;
    }
    return result;
}
Node* perform_if(Node* condition, GOTO_* g1, long long int l1, Node* s1, GOTO_* g2, long long int l2, Node* s2, Node* result) {
    g1->res = condition->res;

    if (s2 == nullptr) {
        // if (cond) stmt;
        //emit_label(l1);  // emit label BEFORE s1 executes
        // backpatch(condition->truelist, l1);
        
        condition->falselist.push_back(g1); // ifFalse jump
         // goto L3
        if(!s1->nextlist.empty())l1 = s1->nextlist[0]->instr_no;
        if (l1 != 0) {
            backpatch(condition->falselist, l1-1);
            g1->instr_no = l1;
            //emit_label(l2);  // end label
        }
        // merge_list(result->nextlist, condition->falselist);

        if (s1 != nullptr) {
            merge_list(result->nextlist, s1->nextlist);
        }
        // if (g2 != nullptr) {
        //     result->nextlist.push_back(g2);
        // }
    } else {
        // if (cond) stmt1; else stmt2;
        assert(l2 != 0);
        assert(g2 != nullptr);

        //backpatch(condition->truelist, l1);
        condition->falselist.push_back(g1);
        //emit_label(l1);  // emit before s1
        if (l2 != 0) {
            backpatch(condition->falselist, l2);
            //emit_label(l2);  // end label
        }
        if (s1 != nullptr) {
            merge_list(result->nextlist, s1->nextlist);
        }
        
        // result->nextlist.push_back(g2); // goto L3
        // condition->falselist.push_back(g1);
        // backpatch(condition->falselist, l2);
        g2->instr_no = l1;
        //emit_label(l2);  // emit before s2

        if (s2 != nullptr) {
            merge_list(result->nextlist, s2->nextlist);
        }
    }

    return result;
}

void perform_switch(long long int l1) {
    // Backpatch any breaks in the switch
    if (!switchBreaks.empty()) {
        backpatch(*switchBreaks.top(),l1);
        delete switchBreaks.top();
        switchBreaks.pop();
    }

    if (!switchExprStack.empty()) {
        switchExprStack.pop();
    }

    if (!switchCaseStack.empty()) {
        delete switchCaseStack.top();
        switchCaseStack.pop();
    }
}

void perform_label_case(Node* c1, long long int l1){
    if (!switchCaseStack.empty()) {
        switchCaseStack.top()->push_back(SwitchCase{c1->res, l1});
         }

}

// Node* perform_label_default(long long int l1,Node* s1, Node* result){
   
// 	return result;

// }

Node* perform_label_identifier(Node* id, long long l1,Node* s1, Node* result){   
	std::string label = id->value;
        long long label_instr = l1;

        // Save the label's instruction location
        label_iden[label] = label_instr;

        // If any gotos are waiting for this label, patch them
        if (goto_iden.find(label) != goto_iden.end()) {
            for (GOTO_* g : goto_iden[label]) {
                g->instr_no = label_instr;
            }
            goto_iden.erase(label);
        }
        return result;
}

Node* perform_while(long long int l1, Node* condition, GOTO_* g1, long long int l2, Node* s1, Node* result, long long int l3){
	backpatch(condition->truelist,l2);
	g1->res = condition->res;
	condition->falselist.push_back(g1);
    backpatch(condition->falselist,l3);
	// merge_list(result->nextlist,condition->falselist);

    if (!continueStack.empty()) {
        backpatch(*continueStack.top(), l1);
        continueStack.pop();
    }
    if (!breakStack.empty()) {
        backpatch(*breakStack.top(), l3);
        breakStack.pop();
    }

	if ( s1 != nullptr ) {
		backpatch(s1->nextlist,l1);
		merge_list(result->nextlist,s1->nextlist);
	}
	GOTO_ * _goto = makeGOTO2(l1);
    return result;
}

Node* perform_do_while(long long int l1,Node* s1, long long int l2,Node* condition,GOTO_* q1,Node* result, long long int l3){
    backpatch(condition->truelist,l1);
	q1->res = condition->res;
	condition->falselist.push_back(q1);
    backpatch(condition->falselist,l3);
	// merge_list(result->nextlist,condition->falselist);
    if (!continueStack.empty()) {
        backpatch(*continueStack.top(), l2);
        continueStack.pop();
    }
    if (!breakStack.empty()) {
        backpatch(*breakStack.top(), l3);
        breakStack.pop();
    }
	if ( s1 != nullptr ) {
		backpatch(s1->nextlist,l2);
		merge_list(result->nextlist,s1->nextlist);
	}
	GOTO_ * _goto = makeGOTO2(l1);
	return result;
}

Node* perform_for(Node* ex1, long long int l1,Node* condition, long long int l2,Node* s1,Node* result, long long int l3){
    if ( condition != nullptr ) {
		backpatch( condition->truelist, l2 );
        backpatch( condition->falselist, l3);
		merge_list(result->nextlist, condition->falselist);
	}
    if (!continueStack.empty()) {
        backpatch(*continueStack.top(), l1);
        continueStack.pop();
    }
    if (!breakStack.empty()) {
        backpatch(*breakStack.top(), l3);
        breakStack.pop();
    }
	if ( s1 != nullptr ) {
		backpatch(s1->nextlist,l1);
		merge_list(result->nextlist, s1->nextlist);
	}
	GOTO_ * _goto = makeGOTO2(l1);
	return result;
}

Node* perform_for_( Node * ex1, long long int l1, Node * condition, GOTO_ * g1, long long int l2, Node * ex2, GOTO_ * g2 , long long int l3, Node* s1, Node* result, long long int l4){
    if ( condition != nullptr ) {
		backpatch( condition->truelist, l3 );
        backpatch( condition->falselist, l4);
		merge_list(result->nextlist, ex2->falselist);
	}
    if (!continueStack.empty()) {
        backpatch(*continueStack.top(), l2);
        continueStack.pop();
    }
    if (!breakStack.empty()) {
        backpatch(*breakStack.top(), l4);
        breakStack.pop();
    }
	g1->instr_no = l3;
	g2->instr_no = l1;
	if ( s1 != nullptr ) {
		backpatch(s1->nextlist,l2);
		merge_list(result->nextlist, s1->nextlist);
	}
	GOTO_ * _goto = makeGOTO2(l2);
	return result;
}


Node* perform_block_item(Node* block_item, Node* result) {
    if (block_item == nullptr) {
        std::cerr << "Error: Null block item.\n";
        return result;
    }
    merge_list(result->nextlist, block_item->nextlist);
    return result;
}

Node* perform_block_item_list(Node* block_item_list,Node* block_item, Node* result) {
    if (block_item_list == nullptr) {
        std::cerr << "Error: Null block item list.\n";
        return result;
    }
    else if(block_item == nullptr) {
        std::cerr << "Error: Null block item.\n";
        return perform_block_item(block_item, result);
    }
    block_item_list->nextlist= block_item->nextlist;
    return block_item_list;
}

Node* perform_expression(Node* expression, Node* result) {
    merge_list(result->nextlist,expression->truelist); 
	merge_list(result->nextlist,expression->falselist); 
	return result;
} 

Node* perform_goto(Node* id,Node* result){
	string label = id->value;
    GOTO_* g = makeGOTO1();
    if (label_iden.find(label) != label_iden.end()) {
        g->instr_no = label_iden[label];
    } 
    else {
        goto_iden[label].push_back(g);
    }
    result->nextlist.push_back(g);
	return result;
}

Node* perform_jump(Node* jump,Node* result, long long int l1,bool inSwitch){
    if (jump->value == "continue") {
		GOTO_ * _goto = makeGOTO1();
        continueStack.top()->push_back(_goto);
	}
	else if(jump->value == "break"){
		GOTO_ * _goto = makeGOTO1();
        if (inSwitch && !switchBreaks.empty()) {
            switchBreaks.top()->push_back(_goto);
        } else {
            breakStack.top()->push_back(_goto);
        }
	}
	else if (jump->value == "return" ) {
		 makeRETURN(nullptr);
	}
    return result;
}

Node* perform_return(Node* id, Node* result) {
    makeRETURN(id->res);
	return result;
}

Node* performArrayAccess(Node* var, Node* index, Node* result) {
    if (var == nullptr || index == nullptr) {
        std::cerr << "Error: Null variable or index in array access.\n";
        return result;
    }

    // Step 1: Create a temporary variable for the address
    Address* temp = create_new_temp_variable();
    Address* temp2 = create_new_temp_variable();
    Address* temp3 = create_new_temp_variable();
    Address* temp4 = create_new_temp_variable();
    currentScope->insertTempSymbol(temp->name, new Type(TypeKind::Primitive, "int", 4), 0, 0,currentOffset); // Insert temp into symbol table
    currentOffset -= 4;
    currentScope->insertTempSymbol(temp2->name, new Type(TypeKind::Primitive, "int", 4), 0, 0,currentOffset);
    currentOffset -= 4;
    currentScope->insertTempSymbol(temp3->name, new Type(TypeKind::Primitive, "int", 4), 0, 0,currentOffset); // check array has issues
    currentOffset -= 4;
    // Step 2: Calculate the address of the array element
    emit("*", index->res, new Address(to_string(index->dataType->size), constant), temp); // T1 = i * size
    emit("+", var->res, temp, temp2); // temp = base_address + offset,   t2 = a + t1
    emit("()", temp2, nullptr, temp3); // temp = address of a[i]
    emit("*", temp3, nullptr, temp4); // temp = *temp2

    // Step 3: Assign the address to the result node
    result->res = temp4;

    return result;
}



Node* perform_func_call_(Node* func_name,Node* result){
    if(func_name->dataType->name == "void"){
        emit("LCall",func_name->res,nullptr,nullptr);
        return result;
    }
    else{
        Address* temp = create_new_temp_variable();
        currentScope->insertTempSymbol(temp->name, func_name->dataType, 0, 0,currentOffset);
        currentOffset -= 4;
        emit("LCall",func_name->res,nullptr,temp);
        result->res = temp;
        return result;
    }
}

Node* perform_func_call(Node* func_name, vector<pair<string,Type*>> arguments,Node* result){
    //null verification
    if(func_name->dataType->name == "void"){
        // if(!arguments.empty()){
            for(int i = arguments.size()-1;i>=0;i--){
                emit("PushParam",new Address(arguments[i].first,VAR),nullptr,nullptr);
            }
            emit("LCall",func_name->res,nullptr,nullptr);
            int stacksize = 0;
            for(int i = arguments.size()-1;i>=0;i--){
                stacksize += arguments[i].second->size;  
            }
            emit("PopParams",new Address(to_string(stacksize),constant),nullptr,nullptr);
            return result;
    }
    else{
        // if(!arguments.empty()){
            for(int i = arguments.size()-1;i>=0;i--){
                emit("PushParam",new Address(arguments[i].first,VAR),nullptr,nullptr);
            }
            Address* temp = create_new_temp_variable();
            currentScope->insertTempSymbol(temp->name, func_name->dataType, 0, 0,currentOffset);
            currentOffset -= 4;
            emit("LCall",func_name->res,nullptr,temp);
            int stacksize = 0;
            for(int i = arguments.size()-1;i>=0;i--){
                stacksize += arguments[i].second->size;  
            }
            emit("PopParams",new Address(to_string(stacksize),constant),nullptr,nullptr);
            
            // emit("LCall",func_name->res,nullptr,temp);
            result->res = temp;
            return result;
        // }
        // else{
        //     Address* temp = create_new_temp_variable();
        //     emit("LCall",func_name->res,nullptr,temp);
        //     result->res = temp;
        //     return result;
        // }
    }   
}

Node* perform_print_func(Node* func_name, Node* arguments, Node* result){
    if(func_name->value == "printf" || func_name->value == "scanf"){
        Address* temp = create_new_temp_variable();
        Address* temp2 = create_new_temp_variable();
        temp2->name = "0";
        Address* temp1 = create_new_temp_variable();
        temp1->name = func_name->value;
        emit("LCall",temp1,nullptr,temp);
        result->res = temp;  //check issues present here
        return result;
    }
    return result;
}