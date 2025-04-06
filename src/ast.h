#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "type.h"



typedef enum EXTRA_Type_{    
    VAR=1,
    constant=2,
    TEMP=3,
    MEM=4,
} variable;

class Address {
    public:
        string name;
        variable type;
        Address(string n, variable t);
};

class _3ac{
    public:
    virtual void print(long long int line_no) = 0; // pure virtual function
    virtual ~_3ac(){}; // virtual destructor
};

class Label {
    public:
        string label;
        Label(string n);
};

class GOTO_ : public _3ac{
    public:
        //  Label* label;
        long long int instr_no;
        Address* res;
        bool condition; 
        GOTO_();
        void print(long long int line_no) override;

};


class Node {
private:
    static unsigned long long int id_counter; // Global ID counter for nodes
    unsigned long long int id; // Unique ID for each node

public:
    string nodeType;
    string value;
    vector<Node*> children;
    vector<pair<string,pair<bool,bool>>> identifiers;
    Type* dataType;
    string storageClass;
    vector<pair<string,Type*>> paramTypes;

    Address* res;
    vector<GOTO_*> truelist;
    vector<GOTO_*> falselist;
    vector<GOTO_*> nextlist;
    vector<GOTO_*> breaklist;
    vector<GOTO_*> continuelist;
    vector<GOTO_*> caselist;
    vector<GOTO_*> returnlist;

    int line_no;
    bool isLValue = false;
    bool isArray = false;
    bool isFunction = false;
    bool isStruct = false;
    bool isPointer = false;
    int argCount = 0;

    // Constructor
    Node(std::string type, std::string val = "", int line_no = 0);

    void addChild(Node* child);
    unsigned long long int getID();

    // Recursive function to generate DOT output
    void dotify(std::ofstream& out);

    // Debugging function to print AST structure
    void print(int depth = 0);

    void addIdentifiers(std::vector<pair<std::string,pair<bool,bool>>>& identifiers);
    void freeIdentifiers();

    // Destructor
    // ~Node();
};

// Global AST root node
extern Node* root;
extern FILE* tacfile;
void generateGraph(Node* root, const std::string& filename);

#endif 
