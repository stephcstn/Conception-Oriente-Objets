#include "liste.hpp"
#include <iostream>
#include <stdexcept>

// =========================================================
// IMPLÉMENTATION DE liste::Node
// =========================================================

Node::Node(int val, Node* nxt) : value(val), next(nxt) {}

// =========================================================
// IMPLÉMENTATION DE liste
// =========================================================

liste::liste() : head(nullptr), tail(nullptr), count(0), version(0) {}

liste::~liste() {
    Node* curr = head;
    while (curr != nullptr) {
        Node* to_delete = curr;
        curr = curr->next;
        delete to_delete;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
    ++version;
}

liste::liste(const liste& rhs) : head(nullptr), tail(nullptr), count(0), version(0) 
{
    Node* curr = rhs.head;
    while (curr != nullptr) {
        add(curr->value);
        curr = curr->next;
    }
    version = rhs.version;
}

liste& liste::operator=(const liste& rhs) {
    if (this == &rhs) {
        return *this;
    }

    clear();

    Node* curr = rhs.head;
    while (curr != nullptr) {
        add(curr->value);
        curr = curr->next;
    }
    version = rhs.version;

    return *this;
}


void liste::add(const int& val) {
    Node* new_node = new Node(val);
    if (head == nullptr) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
    ++count;
    ++version;
}

size_t liste::size() const {
    return count;
}

void liste::clear() {
    Node* curr = head;
    while (curr != nullptr) {
        Node* to_delete = curr;
        curr = curr->next;
        delete to_delete;
    }
    head = tail = nullptr;
    count = 0;
    ++version;
}

int liste::get(size_t index) const {
    if (index >= count || index < 0) {
        throw std::out_of_range("Index hors limites dans liste::get()");
    }
    Node* curr = head;
    for (size_t i = 0; i < index; ++i) {
        curr = curr->next;
    }
    return curr->value;
}

// =========================================================
// IMPLÉMENTATION DE liste::liste_it
// =========================================================

liste::liste_it::liste_it(const liste* lst, Node* start, int ver)
    : parent(lst), current(start), expected_version(ver) {}

bool liste::liste_it::hasNext() const {
    if (parent == nullptr || parent->version != expected_version) {
        std::cerr << "[ERREUR] Modification concurrente detectee dans hasNext() !\n";
        return false;
    }
    return current != nullptr;
}

int liste::liste_it::next() {
    if (parent == nullptr || parent->version != expected_version) {
        std::cerr << "[ERREUR] Modification concurrente detectee dans next() !\n";
        return 0; // NULL en contexte entier
    }
    if (current == nullptr) {
        std::cerr << "[ERREUR] Fin de liste atteinte !\n";
        return 0;
    }
    int val = current->value;
    current = current->next;
    return val;
}

//fonction externe

liste::liste_it liste::iterator() const {
    return liste_it(this, head, version);
}