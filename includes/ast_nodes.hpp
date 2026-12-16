#include "Errors.hpp"
#include "Tokens.hpp"
#include <iostream>
using tkn = Samine::Token;
struct Node{
    virtual ~Node() = default;
    virtual void print() = 0;
};
struct ProgramNode : Node {
    std::vector<Node*> nodes;
    virtual void print() override {
        for (Node* i : nodes){
            i->print();
        }
    }
};
struct TypeNode : Node{
    tkn type;//The types
    virtual void print() override{
        std::cout << "Token in " << type.line << ' ' << type.column << static_cast<int>(type.type);
    }
};
struct LiteralNode : Node {
    Samine::TokenType type;
    std::string value;
    virtual void print() override{
        std::cout << "Node type" << static_cast<int>(type) << value;
    }
};
struct BinExp: Node{
    Node* left;
    Samine::TokenType Op;
    Node* right;
};  
struct VariableDeclarationNode : Node {
    Samine::TokenType type;
    LiteralNode Name;
    bool is_mutable;
    Node* value;
    virtual void print() override{
        std::cout << static_cast<int>(type) << '\n';
        Name.print();
        std::cout << is_mutable;
        value->print();
    }
};