#ifndef SYMTAB_H
#define SYMTAB_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <map>
#include <deque>
#include <sstream>
#include <iomanip>
#include "type.h"

using namespace std;

struct Symbol
{
    string name;
    Type *type; // Changed from string to Type*
    string storageClass;
    int scope;
    bool isArray;
    bool isPointer;
    int size;
    bool isFunction;
    bool isDefined;
    bool istemp;
    vector<pair<string, Type *>> paramTypes; // Updated to use Type* for parameter types
    int lineDefined;
    long long int offset;

    Symbol() : name(""), type(nullptr), scope(0), lineDefined(0) {}
    Symbol(string name, Type *type, int scope, int lineDefined);
};

class SymbolTable
{
private:
    unordered_map<string, Symbol> table;

public:
    string name = "";
    vector<SymbolTable *> children;
    SymbolTable *parent = nullptr;
    long long int scopeCounter = 0;
    SymbolTable(SymbolTable *parent = nullptr);
    bool insertSymbol(pair<string, pair<bool, bool>> name_type, Type *type, int scope, int lineDefined, string storageClass, long long int curroffset);                              // Updated
    void insertsymbols(vector<pair<string, pair<bool, bool>>> &identifiers, Type *type, int scope, int lineDefined, string storageClass, bool inFunction, long long int curroffset); // Updated
    bool insertFuncSymbol(string name, Type *return_type, int scope, int lineDefined, vector<pair<string, Type *>> paramTypes, bool isDefinition, string storageClass);              // Updated
    bool insertTempSymbol(string name, Type *type, int scope, int lineDefined, long long int currOffset);
    SymbolTable *enterFunctionScope(SymbolTable *currscope, string name);
    Symbol *lookup(string name);
    SymbolTable *enterScope();
    SymbolTable *exitScope();
    void display();
};

extern SymbolTable *currentScope;
extern SymbolTable *globalScope;
extern long long int currentOffset;
#endif // SYMTAB_H
