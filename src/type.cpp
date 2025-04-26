#include "type.h"
#include <iostream>

// Constructor for primitive types
Type::Type(TypeKind kind, string name, int size) {
    this->kind = kind;
    this->name = name;
    this->size = size;
    this->baseType = nullptr;
}

// Constructor for pointers and arrays
Type::Type(TypeKind kind, Type* baseType, int size) {
    this->kind = kind;
    this->baseType = baseType;
    this->size = size;
}

// Constructor for functions
// Type::Type(TypeKind kind, vector<Type*> paramTypes, Type* returnType) {
//     this->kind = kind;
//     this->paramTypes = paramTypes;
//     this->baseType = returnType; // Return type stored in baseType
//     this->size = 0; // Functions don't have a "size"
// }

// Convert type to readable string
string Type::toString() const {
    switch (kind) {
        case TypeKind::Primitive: return name;
        case TypeKind::Array: return baseType->toString() + "[]";
        case TypeKind::Pointer: return baseType->toString() + "*";
        // case TypeKind::Function: {
        //     string result = baseType->toString() + " (";
        //     for (size_t i = 0; i < paramTypes.size(); i++) {
        //         result += paramTypes[i]->toString();
        //         if (i < paramTypes.size() - 1) result += ", ";
        //     }
        //     return result + ")";
        // }
        case TypeKind::Struct: return "struct " + name;
        case TypeKind::Union: return "union " + name;
        case TypeKind::Void: return "void";
        default: return "undefined";
    }
}


Type* getResultType(Type* operandType, string op) {
    if (op == "-") {
        if (operandType->name == "int" || operandType->name == "float" || operandType->name == "double") {
            return operandType;
        }
    }
    else if (op == "+") {
        if (operandType->name == "int" || operandType->name == "float" || operandType->name == "double") {
            return operandType;
        }
    }
    else if (op == "!") {
        if (!operandType->isPointer && !operandType->isArray && !operandType->isFunction) {
            return new Type(TypeKind::Primitive, "bool", 1); // logical not returns bool
        }
    }
    else if (op == "~") {
        if (operandType->name == "int") {
            return operandType;
        }
    }
    else if (op == "*") {
        if (operandType->isPointer) {
            return operandType->baseType;  // dereferencing: result type is what the pointer points to
        }
    }
    else if (op == "&") {
        Type* atype = new Type(TypeKind::Pointer, operandType, 8);
        atype->isPointer = true;
        return atype; // address-of operator: result type is pointer to the operand type
    }

    // If we reach here, it's an invalid operation
    return new Type(TypeKind::Undefined, "type_error", 4);
}
 // Get result type for unary operations


pair<bool,int> areCompatible(Type* type1, Type* type2, string op){
    if(op == "*" || op == "/" || op == "+" || op == "-" || op == "*=" || op == "/=" || op == "+=" || op == "-="){
        if(type1->name == type2->name){
            if((type1->name == "int" || type1->name == "double" || type1->name == "float") && !type1->isPointer && !type1->isArray && !type1->isFunction){
                return {true,0};
            }
            else return {false,0};
        }
        else{
           if(!type1->isPointer && !type1->isArray && !type1->isFunction && !type2->isPointer && !type2->isArray && !type2->isFunction){
                if((type1->name == "int" && (type2->name == "float" || type2->name == "double") && (op != "*=" || op != "/=" || op != "+=" || op != "-="))){
                    // type1 = type2;
                    //promoting type
                    return {true,1};
                }
                if(type2->name == "int" && (type1->name == "float" || type1->name == "double")){
                    // type2 = type1;
                    //promoting type
                    return {true,2};
                }
                if((type1->name == "float" && type2->name == "double") && (op != "*=" || op != "/=" || op != "+=" || op != "-=") ){
                    // type1 = type2;
                    //promoting type
                    return {true,1};
                }
                if(type2->name == "float" && type1->name == "double"){
                    // type2 = type1;
                    //promoting type
                    return {true,2};
                }
                if((type1->name == "char" && (type2->name == "float" || type2->name == "double" || type2->name == "int")) && (op != "*=" || op != "/=" || op != "+=" || op != "-=")){
                    // type1 = type2;
                    //promoting type
                    return {true,1};
                }
                if((type2->name == "char" && (type1->name == "float" || type1->name == "double" || type1->name == "int"))){
                    // type2 = type1;
                    //promoting type
                    return {true,2};
                }
                return {false,0}; // incompatible types

            }
            else{ return {false,0};}    
        }
    }
    else if(op == "%" || op == ">>" || op == "<<" || op == "&" || op == "|" || op == "^" || op == "%=" || op == ">>=" || op == "<<=" || op == "&=" || op == "|=" || op == "^="){
        if(type1->name == "int" && type2->name == "int" && !type1->isPointer && !type1->isArray && !type1->isFunction && !type2->isPointer && !type2->isArray && !type2->isFunction){
            return {true,0};
        }
        else{
            return {false,0};
        }
    }
    else if(op == "&&" || op == "||"){
        if((type1->name == "int" || type1->name == "bool") && (type2->name == "int" || type2->name == "bool") && !type1->isPointer && !type1->isArray && !type1->isFunction && !type2->isPointer && !type2->isArray && !type2->isFunction){
            return {true,0};
        }
        else{
            return {false,0};
        }
    }
    else if(op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" || op == ">="){
        if(!type1->isPointer && !type1->isArray && !type1->isFunction &&
           !type2->isPointer && !type2->isArray && !type2->isFunction) {
    
            if(type1->name == type2->name){
                return {true, 0}; // same types, no promotion needed
            }
    
            // Allow numeric promotions
            if(type1->name == "int" && (type2->name == "float" || type2->name == "double")){
                return {true, 1}; // promote type1 to type2
            }
            if(type2->name == "int" && (type1->name == "float" || type1->name == "double")){
                return {true, 2}; // promote type2 to type1
            }
            if(type1->name == "float" && type2->name == "double"){
                return {true, 1}; // promote type1 to type2
            }
            if(type2->name == "float" && type1->name == "double"){
                return {true, 2}; // promote type2 to type1
            }
            if(type1->name == "char" && (type2->name == "int" || type2->name == "float" || type2->name == "double")){
                return {true, 1}; // promote type1 to type2
            }
            if(type2->name == "char" && (type1->name == "int" || type1->name == "float" || type1->name == "double")){
                return {true, 2}; // promote type2 to type1
            }
    
            return {false, 0}; // incompatible
        }
        else if(type1->isPointer && type2->isPointer){
            if(type1->name == type2->name){
                return {true, 0}; // same pointer types
            }
            else return {false, 0}; // pointer/array/function involved: not supported here
        }
        else return {false, 0}; // incompatible types
    }
    else if(op == "="){
        if(type1->name == type2->name && !type1->isPointer && !type1->isArray && !type1->isFunction && !type2->isPointer && !type2->isArray && !type2->isFunction){
            if(type1->name == type2->name){
                return {true,0};
            }
            if(type2->name == "int" && (type1->name == "float" || type1->name == "double")){
                return {true, 2}; // promote type2 to type1
            }
            // if(type1->name == "int" && (type2->name == "float" || type2->name == "double")){
            //     return {true, 1}; // demote type2 to type1
            // }
            if(type2->name == "float" && type1->name == "double"){
                return {true, 2}; // promote type2 to type1
            }
            // if(type1->name == "float" && type2->name == "double"){
            //     return {true, 1}; // demote type2 to type1
            // }
            if(type2->name == "char" && (type1->name == "int" || type1->name == "float" || type1->name == "double")){
                return {true, 2}; // promote type2 to type1
            }

            return {false,0};
            
        }
        else if(type1->isPointer && type2->isPointer){
            if(type1->baseType == type2->baseType){
                return {true,0};
            }
            else return {false,0};
        }
        else{
            cout<<type1->name<<" "<<type2->name<<endl;
            cout<<type1->isPointer<<" "<<type2->isPointer<<endl;
            return {false,0};
        } 
    }
    else return {false,0};
}