#pragma once

struct Node {
    std::string key;
    int* val;
    Node *next;
    Node(const std::string &k,int* v, Node* n); //const important
};

struct Pair {
    std::string key;
    int* val;
};

class Alist {
    private:
    Node* head;
    size_t lenght;

    public:
    Alist();
    ~Alist();
    Alist(const Alist &rhs);
    Alist &operator=(const Alist &rhs);
    int* operator[](const std::string key);
    const int* operator[](const std::string key) const;
    void add(const std::string key, int* val);
    void remove(const std::string key);
    Alist &operator+=(const Pair &pair);
    Alist &operator-=(const std::string key);
    Alist operator+(const Pair &pair) const;
    Alist operator-(const std::string key) const;
    bool operator==(const std::string &key) const;

    class Alist_it {
        private:
        const Node *current;
        public:
        Alist_it();
        ~Alist_it();
        Alist_it(const Alist_it &rhs);
        Alist_it &operator=(const Alist_it &rhs);
        Alist_it &operator++();
        const Pair operator*() const;
        bool operator!=(const Alist_it &rhs) const;
        bool operator==(const Alist_it &rhs) const;
    };
    Alist_it begin() const;
    Alist_it end() const;
};

bool operator==(const std::string &key,const Alist &rhs); //commutativité
std::ostream& operator<<(std::ostream& os, const Alist& l);



