#include <./include/assocstrlist.hpp>

#include <iostream>

Node::Node(const std::string &k,int* v, Node* n) : key(k), val(v), next(n) {}

Alist::Alist() : head(nullptr) , lenght(0) {}

Alist::~Alist() : {
    Node* current = head;
    while (current->next != nullptr){
        delete current;
        current = current->next;
    }

    delete head;
    lenght = 0;
}