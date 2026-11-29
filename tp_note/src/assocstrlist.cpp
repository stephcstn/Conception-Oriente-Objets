#include "../include/assocstrlist.hpp"
#include <iostream>

// implementation node

Node::Node(const std::string &k, int* v, Node* n) : key(k), val(v), next(n) {}

// implementation error

Assocstrexception::Assocstrexception(const std::string& message) : std::runtime_error(message) {}

// implementation alist

Alist::Alist() : head(nullptr) , lenght(0) {}

Alist::~Alist() {
    Node* curr = head;
    while (curr != nullptr) {
        Node* to_delete = curr;
        curr = curr->next;
        delete to_delete;
    }
    head = nullptr;
    lenght = 0;
}

Alist::Alist(const Alist &rhs) : head(nullptr) , lenght(0) {
    Node* curr = rhs.head;
    while (curr != nullptr) {
        add(curr->key,curr->val);
        curr = curr->next;
    }
}

Alist &Alist::operator=(const Alist &rhs){
    if (this == &rhs) {
        return *this;
    }

    clear();

    Node* curr = rhs.head;
    while (curr != nullptr) {
        add(curr->key,curr->val);
        curr = curr->next;
    }
    return *this;
}

// fonctions 

void Alist::add(const std::string& key, int* val){
    Node* new_node = new Node(key,val);
    new_node->next = head;
    head = new_node;
    ++lenght;
}

void Alist::remove(const std::string& key) {
    Node* curr = head;
    Node* prev = nullptr;

    while (curr != nullptr) {
        if (curr->key == key) {
            if (prev != nullptr){
                prev->next = curr->next;
            } else {
                head = curr->next;
            }
            delete curr;
            --lenght;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void Alist::clear(){
    Node* curr = head;
    while (curr != nullptr) {
        Node* to_delete = curr;
        curr = curr->next;
        delete to_delete;
    }
    head = nullptr;
    lenght = 0;
}

// operateurs

int* Alist::operator[](const std::string key){
    Node* curr = head;

    while (curr != nullptr) {
        if (curr->key == key) {
            return curr->val;
        }
        curr = curr->next;
    }
    throw Assocstrexception("La clé n'existe pas");
}

const int* Alist::operator[](const std::string key) const{
    Node* curr = head;

    while (curr != nullptr) {
        if (curr->key == key) {
            return curr->val;
        }
        curr = curr->next;
    }
    throw Assocstrexception("La clé n'existe pas");
}

Alist &Alist::operator+=(const Pair &pair){
    this->add(pair.key,pair.val);
    return *this;
}

Alist &Alist::operator-=(const std::string key){
    this->remove(key);
    return *this;
}

Alist Alist::operator+(const Pair &pair) const{
    Alist res(*this);
    res.add(pair.key,pair.val);
    return res;
}
Alist Alist::operator-(const std::string key) const{
    Alist res(*this);
    res.remove(key);
    return res;
}

bool Alist::operator==(const std::string &key) const{
    Node* curr = head;

    while (curr != nullptr) {
        if (curr->key == key) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

//commutativité
bool operator==(const std::string& key, const Alist& rhs) {
    return rhs == key; // Réutilise Alist::operator==(const std::string&) const
}

// accesseur

size_t Alist::l() const{
    return lenght;
}

// implementation iterateur

Alist::Alist_it::Alist_it(const Node *l) : current(l){}

Alist::Alist_it &Alist::Alist_it::operator++(){
    if (current != nullptr){
        current = current->next;
    }
    return *this;
}

const Pair Alist::Alist_it::operator*() const{
    if (current != nullptr){
        return Pair{current->key,current->val};
    }
    throw Assocstrexception("Itérateur hors limites");
}

bool Alist::Alist_it::operator!=(const Alist_it &rhs) const{
    return current != rhs.current; // compare addresse mémoire
}
bool Alist::Alist_it::operator==(const Alist_it &rhs) const{
    return current == rhs.current;
}

Alist::Alist_it Alist::begin() const{
    return Alist_it(this->head);
}

Alist::Alist_it Alist::end() const{
    return Alist_it(nullptr);
}

std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << p.key << " : ";
    if (p.val != nullptr) {
        os << *(p.val);
    } else {
        os << "null";
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const Alist& l) {
    os << "[" << l.l() << "] { ";
    for (const Pair& i : l) {
        os << i << " ";
    }
    os << "}";
    return os;
}