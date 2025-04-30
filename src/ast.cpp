#include "ast.h"


unsigned long long int Node::id_counter = 0; // Initialize static member

FILE* tacfile = nullptr; // Initialize tacfile pointer

//constructor
GOTO_::GOTO_() : res(nullptr), condition(false), instr_no(0) {};

// Constructor
Node::Node(std::string type, std::string val, int line_no)
    : nodeType(type), value(val), line_no(line_no) {
    id = id_counter++; // Assign a unique ID
}

void Node::addChild(Node* child) {
    children.push_back(child);
}

unsigned long long int Node::getID() {
    return id;
}

void Node::dotify(std::ofstream& out) {
    out << "  node" << id << " [label=\"" << nodeType;
    if (!value.empty()) out << " (" << value << ")";
    out << "\"];\n";

    for (Node* child : children) {
        out << "  node" << id << " -> node" << child->getID() << ";\n";
        child->dotify(out); // Recursively generate child nodes
    }
}

void Node::print(int depth) {
    for (int i = 0; i < depth; i++) std::cout << "  ";
    std::cout << nodeType;
    if (!value.empty()) std::cout << " (" << value << ")";
    std::cout << " [Line: " << line_no << "]\n";

    for (Node* child : children) {
        child->print(depth + 1);
    }
}

void Node::addIdentifiers(std::vector<pair<std::string,pair<bool,bool>>>& identifiers) {
    for (auto id : identifiers) {
        this->identifiers.push_back(id);
    }
}

void Node::freeIdentifiers() {
    identifiers.clear();
}

// Destructor to free memory
// Node::~Node() {
//     for (Node* child : children) {
//         delete child;
//     }
// }

// Define the global AST root node
Node* root = nullptr;

void generateGraph(Node* root, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: Could not open file for writing\n";
        return;
    }
    out << "digraph AST {\n";
    if (root) {
        root->dotify(out);
    }
    out << "}\n";
    out.close();
    //std::cout << "Graph saved to " << filename << "\n";
}

