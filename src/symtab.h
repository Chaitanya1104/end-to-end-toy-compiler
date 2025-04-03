#ifndef SYMTAB_H
#define SYMTAB_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <map>
#include <deque>
#include <sstream>
#include "type.h"

using namespace std;

struct Symbol {
    string name;
    Type* type; // Changed from string to Type*
    int scope;
    bool isArray;
    int size;
    bool isFunction;
    vector<Type*> paramTypes; // Updated to use Type* for parameter types
    int lineDefined;

    Symbol() : name(""), type(nullptr), scope(0), lineDefined(0) {}
    Symbol(string name, Type* type, int scope, int lineDefined);
};

class SymbolTable {
    private:
        unordered_map<string, Symbol> table;
        SymbolTable* parent;

    public:
        SymbolTable(SymbolTable* parent = nullptr);
        bool insertSymbol(string name, Type* type, int scope, int lineDefined); // Updated
        void insertsymbols(vector<string>& identifiers, Type* type, int scope, int lineDefined); // Updated
        bool insertFuncSymbol(string name, Type* type, int scope, int lineDefined, vector<Type*> paramTypes); // Updated
        Symbol* lookup(string name);
        SymbolTable* enterScope();
        SymbolTable* exitScope();
        void display();
};


#endif // SYMTAB_H
