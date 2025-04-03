#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "type.h"

class Node {
private:
    static unsigned long long int id_counter; // Global ID counter for nodes
    unsigned long long int id; // Unique ID for each node

public:
    std::string nodeType;
    std::string value;
    std::vector<Node*> children;
    std::vector<std::string> identifiers;
    Type* dataType;
    int line_no;
    bool isLValue = false;

    // Constructor
    Node(std::string type, std::string val = "", int line_no = 0);

    void addChild(Node* child);
    unsigned long long int getID();

    // Recursive function to generate DOT output
    void dotify(std::ofstream& out);

    // Debugging function to print AST structure
    void print(int depth = 0);

    void addIdentifiers(std::vector<std::string>& identifiers);
    void freeIdentifiers();

    // Destructor
    // ~Node();
};

// Global AST root node
extern Node* root;
void generateGraph(Node* root, const std::string& filename);

#endif 
