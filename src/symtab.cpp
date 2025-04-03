#include "symtab.h"

Symbol::Symbol(string name, Type* type, int scope, int lineDefined)
    : name(name), type(type), scope(scope), isArray(false), size(0), isFunction(false), lineDefined(lineDefined) {}

SymbolTable::SymbolTable(SymbolTable* parent) : parent(parent) {}

bool SymbolTable::insertSymbol(string name, Type* type, int scope, int lineDefined) {
    if (!type) {
        cerr << "Error: Null type passed to insertsymbols.\n";
        return false;
    }
    if (table.find(name) != table.end()) {
        cout << "Error: '" << name << "' is already declared in this scope.\n";
        return false;
    }
    table[name] = Symbol(name, type, scope, lineDefined);
    return true;
}

void SymbolTable::insertsymbols(vector<string>& identifiers, Type* type, int scope, int lineDefined) {
    if(!identifiers.size())return;
    if (!type) {
        cerr << "Error: Null type passed to insertsymbols.\n";
        cerr << identifiers[0] << "\n";
        return;
    }
    for(string id : identifiers) {
        insertSymbol(id, type, scope, lineDefined);
    }

}

bool SymbolTable::insertFuncSymbol(string name, Type* type, int scope, int lineDefined, vector<Type*> paramTypes) {
    if (table.find(name) != table.end()) {
        cout << "Error: '" << name << "' is already declared in this scope.\n";
        return false;
    }
    table[name] = Symbol(name, type, scope, lineDefined);
    table[name].isFunction = true;
    table[name].paramTypes = paramTypes;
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
        cout << entry.second.name << "\t" << entry.second.type->toString() << "\t"
             << entry.second.scope << "\t" << entry.second.lineDefined << "\n";
    }
    cout << "--------------------------------------------------\n";
}


