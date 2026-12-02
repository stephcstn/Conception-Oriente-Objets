#pragma once
#include <string>
#include <cstddef>

struct Item {
    int id;
    std::string name;
    double price;
    int quantity;
};

struct ItemNode {
    Item data;
    ItemNode* next;
};

class InventoryManager {
private:
    ItemNode* head;
    ItemNode* tail;
    std::size_t count;

public:
    InventoryManager();
    ~InventoryManager();
    InventoryManager(const InventoryManager& rhs);
    InventoryManager& operator=(const InventoryManager& rhs);

    void addItem(int id, const std::string& name, double price, int quantity);
    void clear();
    std::size_t size() const;
    const ItemNode* getHead() const;

    bool saveToText(const std::string& filename) const;
    bool loadFromText(const std::string& filename);
};