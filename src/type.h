#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>

using namespace std;

// Enum for type categories
enum class TypeKind {
    Primitive,   // int, float, char, etc.
    Array,       // int[], float[], etc.
    Pointer,     // int*, float*, etc.
    Function,    // int foo(int, float)
    Struct,      // struct type
    Union,       // union type
    Void,        // void
    Undefined    // For error handling
};

// Class to represent a type
class Type {
public:
    TypeKind kind;              // Type category
    string name;                // Type name (e.g., "int", "float", "customStruct")
    int size;                   // Size in bytes (can be computed later)
    Type* baseType;             // Used for arrays/pointers (e.g., int* → baseType is int)
    vector<Type*> paramTypes;   // Used for function parameters

    // Constructors
    Type(TypeKind kind, string name, int size);
    Type(TypeKind kind, Type* baseType, int size); // Pointer or Array
    Type(TypeKind kind, vector<Type*> paramTypes, Type* returnType); // Function

    // Utility Functions
    string toString() const; // Convert type to readable string
};

#endif
