#include "symtab.h"

Symbol::Symbol(string name, Type* type, int scope, int lineDefined)
    : name(name), type(type), scope(scope), isArray(false), size(0), isFunction(false), lineDefined(lineDefined), istemp(false) {}

SymbolTable::SymbolTable(SymbolTable* parent) : parent(parent),scopeCounter(scopeCounter+1) {}

bool SymbolTable::insertSymbol(pair<string,pair<bool,bool>> name_type, Type* data_type, int scope, int lineDefined, string storageClass,long long int currOffset) {
    if (!data_type) {
        cerr << "Error: Null type passed to insertsymbols.\n";
        return false;
    }
    if (table.find(name_type.first) != table.end()) {
        cerr << "Error: '" << name_type.first << "' is already declared in this scope.\n";
        return false;
    }
    
    table[name_type.first] = Symbol(name_type.first, data_type, scope, lineDefined);
    table[name_type.first].storageClass = storageClass;
    if(currOffset==1){
        //global or func param
    }
    else if(name_type.second.second){
        table[name_type.first].offset = currOffset-8;//pointers
    }
    else{
         table[name_type.first].offset = currOffset-4;//int
    }
    //for arrays
    table[name_type.first].isArray = name_type.second.first;
    table[name_type.first].type->isArray = name_type.second.first;
    //for pointers
    table[name_type.first].isPointer = name_type.second.second;
    table[name_type.first].type->isPointer = name_type.second.second;
    // cout<<name_type.first<<" "<<table[name_type.first].type->isPointer<<endl;
    return true;
}

bool SymbolTable::insertTempSymbol(string name, Type* data_type, int scope, int lineDefined, long long int currOffset) {
    if (!data_type) {
        cerr << "Error: Null type passed to insertTempSymbol.\n";
        return false;
    }
    if (table.find(name) != table.end()) {
        cerr << "Error: '" << name << "' is already declared in this scope.\n";
        return false;
    }
    
    table[name] = Symbol(name, data_type, scope, lineDefined);
    table[name].istemp = true;
    table[name].isPointer = false;
    table[name].offset = currOffset - 4;//pointer update required
    return true;
}

void SymbolTable::insertsymbols(vector<pair<string,pair<bool,bool>>>& identifiers, Type* data_type, int scope, int lineDefined, string storageClass, bool inFunction,long long int currOffset) {
    if(!identifiers.size())return;
    if (!data_type) {
        cerr << "Error: Null type passed to insertsymbols.\n";
        cerr << identifiers[0].first << "\n";
        return;
    }
    if(!inFunction)currOffset = 1;
    for(auto id : identifiers) {
        insertSymbol(id, data_type, scope, lineDefined, storageClass,currOffset);
        if(inFunction){
            if(id.second.second)currOffset -=8;
            else currOffset -= 4;
        }
    }

}

bool SymbolTable::insertFuncSymbol(string name, Type* return_type, int scope, int lineDefined, vector<pair<string,Type*>> paramTypes, bool isDefinition = false, string storageClass = "") {
    if (!return_type) {
        cerr << "Error: Null return type passed to insertFuncSymbol.\n";
        cerr << name << "\n";
        return false;
    }
    if (table.find(name) != table.end()) {
        cout << "Error: '" << name << "' is already declared in this scope.\n";
        return false;
    }
    table[name] = Symbol(name, return_type, scope, lineDefined);
    table[name].isFunction = true;
    table[name].isPointer = false;
    table[name].storageClass = storageClass;
    table[name].offset = 0;
    if(!paramTypes.empty())table[name].paramTypes = paramTypes;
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
    SymbolTable* newScope = new SymbolTable(this);
    children.push_back(newScope);
    return newScope;
}

SymbolTable* SymbolTable::exitScope() {
    if (!parent) {
        cerr << "Error: No parent scope to exit to.\n";
        return nullptr;
    }
    // display();
    return parent;
}

// void SymbolTable::display() {
//     cout << "--------------------------------------------------\n";
//     cout << "Symbol Table (Current Scope):\n";
//     cout << "--------------------------------------------------\n";
//     cout << "Name\tType\tScope\tLine\n";
//     for (auto& entry : table) {
//         cout << entry.second.name << "\t" << entry.second.type->toString() << "\t"
//              << entry.second.scope << "\t" << entry.second.lineDefined << "\t" << entry.second.isArray << "\t" << entry.second.isPointer << "\n";
//     }
//     cout << "--------------------------------------------------\n";
// }

SymbolTable* currentScope = nullptr;
SymbolTable* globalScope = nullptr;
long long int currentOffset = 0;



void SymbolTable::display() {
    cout << "==================================================\n";
    cout << "Symbol Table (Current Scope Only):\n";
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Name"
         << setw(15) << "Type"
         << setw(8)  << "Scope"
         << setw(8)  << "Line"
         << setw(8)  << "Func"
         << setw(8)  << "Array"
         << setw(10) << "Pointer"
         << setw(8)  << "Offset"
         << "Params\n";
    cout << "--------------------------------------------------\n";
    cout << name << " (Scope: " << scopeCounter << ")\n";
    cout << "--------------------------------------------------\n";
    for (const auto& entry : table) {
        const Symbol& sym = entry.second;
        cout << left << setw(15) << sym.name
             << setw(15) << (sym.type ? sym.type->toString() : "null")
             << setw(8)  << sym.scope
             << setw(8)  << sym.lineDefined
             << setw(8)  << (sym.isFunction ? "yes" : "no")
             << setw(8)  << (sym.isArray ? "yes" : "no")
             << setw(10) << (sym.isPointer ? "yes" : "no")
             << setw(8)  << sym.offset ;

        if (sym.isFunction && !sym.paramTypes.empty()) {
            cout << "(";
            for (size_t i = 0; i < sym.paramTypes.size(); ++i) {
                cout << sym.paramTypes[i].first << ":"
                     << (sym.paramTypes[i].second ? sym.paramTypes[i].second->toString() : "null");
                if (i != sym.paramTypes.size() - 1) cout << ", ";
            }
            cout << ")";
        } else {
            cout << "-";
        }

        cout << "\n";
    }

    cout << "==================================================\n";
}



