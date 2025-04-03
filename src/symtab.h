#ifndef SYMTAB_H
#define SYMTAB_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <map>
#include <deque>
#include <sstream>

using namespace std;

struct Symbol {
    string name;
    string type;
    string scope;
    bool isArray;
    int size;
    bool isFunction;
    vector<string> paramTypes;
    //string returnType;
    int lineDefined;

    Symbol(string name, string type, string scope, int lineDefined);
};

class SymbolTable {
    private:
        unordered_map<string, Symbol> table;
        SymbolTable* parent;

    public:
        SymbolTable(SymbolTable* parent = nullptr);
        bool insertSymbol(string name, string type, string scope, int lineDefined);
        bool insertFuncSymbol(string name, string type, string scope, int lineDefined, vector<string> paramTypes);
        Symbol* lookup(string name);
        SymbolTable* enterScope();
        SymbolTable* exitScope();
        void display();
};


#endif // SYMTAB_H
