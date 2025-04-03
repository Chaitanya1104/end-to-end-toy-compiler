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
Type::Type(TypeKind kind, vector<Type*> paramTypes, Type* returnType) {
    this->kind = kind;
    this->paramTypes = paramTypes;
    this->baseType = returnType; // Return type stored in baseType
    this->size = 0; // Functions don't have a "size"
}

// Convert type to readable string
string Type::toString() const {
    switch (kind) {
        case TypeKind::Primitive: return name;
        case TypeKind::Array: return baseType->toString() + "[]";
        case TypeKind::Pointer: return baseType->toString() + "*";
        case TypeKind::Function: {
            string result = baseType->toString() + " (";
            for (size_t i = 0; i < paramTypes.size(); i++) {
                result += paramTypes[i]->toString();
                if (i < paramTypes.size() - 1) result += ", ";
            }
            return result + ")";
        }
        case TypeKind::Struct: return "struct " + name;
        case TypeKind::Union: return "union " + name;
        case TypeKind::Void: return "void";
        default: return "undefined";
    }
}
