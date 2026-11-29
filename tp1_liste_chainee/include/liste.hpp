#pragma once
#include <cstddef>

struct Node {
        int value;
        Node* next;
        Node(int val, Node* nxt = nullptr);
};

class liste {
private:
    Node* head;
    Node* tail;
    size_t count;
    int version;

public:
    // Forme canonique
    liste();
    ~liste();
    liste(const liste& rhs);
    liste& operator=(const liste& rhs); 

    void add(const int& val);
    size_t size() const;
    void clear();
    int get(size_t index) const;

    class liste_it {
    private:
        const liste* parent;
        Node* current;
        int expected_version;

    public:
        liste_it(const liste* lst, Node* start, int ver);

        bool hasNext() const;
        int next();
    };

    liste_it iterator() const;
};
