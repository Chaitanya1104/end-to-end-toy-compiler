#include "symtab.h"

Symbol::Symbol(string name, string type, string scope, int lineDefined)
    : name(name), type(type), scope(scope), isArray(false), size(0), isFunction(false), lineDefined(lineDefined) {}

SymbolTable::SymbolTable(SymbolTable* parent) : parent(parent) {}

bool SymbolTable::insertSymbol(string name, string type, string scope, int lineDefined) {
    if (table.find(name) != table.end()) {
        cout << "Error: '" << name << "' is already declared in this scope.\n";
        return false;
    }
    table[name] = Symbol(name, type, scope, lineDefined);
    return true;
}

bool SymbolTable::insertFuncSymbol(string name, string type, string scope, int lineDefined, vector<string> paramTypes) {
    if (table.find(name) != table.end()) {
        cout << "Error: '" << name << "' is already declared in this scope.\n";
        return false;
    }
    table[name] = Symbol(name, type, scope, lineDefined);
    table[name].isFunction = true;
    table[name].paramTypes = paramTypes;
    // table[name].returnType = returnType; // Uncomment if needed
    return true;
}


Symbol* SymbolTable::lookup(string name) {
    if (table.find(name) != table.end()) {
        return &table[name];
    } else if (parent) {
        return parent->lookup(name);
    }
    return nullptr;
}

SymbolTable* SymbolTable::enterScope() {
    return new SymbolTable(this);
}

SymbolTable* SymbolTable::exitScope() {
    return parent;
}

void SymbolTable::display() {
    cout << "--------------------------------------------------\n";
    cout << "Symbol Table (Current Scope):\n";
    cout << "--------------------------------------------------\n";
    cout << "Name\tType\tScope\tLine\n";
    for (auto& entry : table) {
        cout << entry.second.name << "\t" << entry.second.type << "\t"
             << entry.second.scope << "\t" << entry.second.lineDefined << "\n";
    }
    cout << "--------------------------------------------------\n";
}


