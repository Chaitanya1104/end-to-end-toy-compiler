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

class Address{
    public:
        string name;
        variable type;
        Address(string n, variable t);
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
    vector<string> truelist;
    vector<string> falselist;
    vector<string> nextlist;
    vector<string> breaklist;
    vector<string> continuelist;
    vector<string> returnlist;
    
    int line_no;
    bool isLValue = false;
    bool isArray = false;
    bool isFunction = false;
    bool isStruct = false;
    bool isPointer = false;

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
void generateGraph(Node* root, const std::string& filename);

#endif 
