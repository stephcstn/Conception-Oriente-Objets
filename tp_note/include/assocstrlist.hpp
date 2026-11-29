#pragma once
#include <string>
#include <cstddef>
#include <ostream>

struct Node {
    std::string key;
    int* val;
    Node *next;
    Node(const std::string &k,int* v, Node* n = nullptr); //const important
};

struct Pair {
    std::string key;
    int* val;
};

class Assocstrexception : public std::runtime_error {
public:
    Assocstrexception(const std::string& message);
};

class Alist {
    private:
    Node* head;
    size_t lenght;

    public:
    //Forme canonique
    Alist();
    ~Alist();
    Alist(const Alist &rhs);
    Alist &operator=(const Alist &rhs);

    //Fonctions
    void add(const std::string& key, int* val);
    void remove(const std::string& key);
    void clear();

    //operateurs
    int* operator[](const std::string key);
    const int* operator[](const std::string key) const;
    Alist &operator+=(const Pair &pair);
    Alist &operator-=(const std::string key);
    Alist operator+(const Pair &pair) const;
    Alist operator-(const std::string key) const;
    bool operator==(const std::string &key) const;

    //accesseurs
    size_t l() const;

    class Alist_it {
        private:
        const Node *current;
        public:
        Alist_it(const Node *l);
        Alist_it &operator++();
        const Pair operator*() const;
        bool operator!=(const Alist_it &rhs) const;
        bool operator==(const Alist_it &rhs) const;
    };
    Alist_it begin() const;
    Alist_it end() const;
};

bool operator==(const std::string &key,const Alist &rhs); //commutativité
std::ostream& operator<<(std::ostream& os, const Pair& p);
std::ostream& operator<<(std::ostream& os, const Alist& l);



