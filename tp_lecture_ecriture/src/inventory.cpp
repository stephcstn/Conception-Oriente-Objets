#include "inventory.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

// =========================================================
// GESTION MÉMOIRE & FORME CANONIQUE
// =========================================================

InventoryManager::InventoryManager()
    : head(nullptr), tail(nullptr), count(0) {}

InventoryManager::~InventoryManager() {
    clear();
}

InventoryManager::InventoryManager(const InventoryManager& rhs)
    : head(nullptr), tail(nullptr), count(0) {
    ItemNode* curr = rhs.head;
    while (curr != nullptr) {
        addItem(curr->data.id, curr->data.name, curr->data.price, curr->data.quantity);
        curr = curr->next;
    }
}

InventoryManager& InventoryManager::operator=(const InventoryManager& rhs) {
    if (this != &rhs) {
        clear();
        ItemNode* curr = rhs.head;
        while (curr != nullptr) {
            addItem(curr->data.id, curr->data.name, curr->data.price, curr->data.quantity);
            curr = curr->next;
        }
    }
    return *this;
}

void InventoryManager::addItem(int id, const std::string& name, double price, int quantity) {
    ItemNode* node = new ItemNode{{id, name, price, quantity}, nullptr};
    if (tail == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;
}

void InventoryManager::clear() {
    ItemNode* curr = head;
    while (curr != nullptr) {
        ItemNode* toDelete = curr;
        curr = curr->next;
        delete toDelete;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

std::size_t InventoryManager::size() const { return count; }
const ItemNode* InventoryManager::getHead() const { return head; }

// =========================================================
// PARTIE 1 : LECTURE / ÉCRITURE TEXTE
// Format : id;name;price;quantity
// =========================================================

bool InventoryManager::saveToText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    ItemNode* curr = head;
    while (curr != nullptr) {
        out << curr->data.id << ';'
            << curr->data.name << ';'
            << curr->data.price << ';'
            << curr->data.quantity << '\n';
        curr = curr->next;
    }

    return out.good();
}

bool InventoryManager::loadFromText(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    clear();
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string idStr, name, priceStr, qtyStr;

        // Découpage autour du séparateur ';'
        if (!std::getline(iss, idStr, ';') ||
            !std::getline(iss, name, ';') ||
            !std::getline(iss, priceStr, ';') ||
            !std::getline(iss, qtyStr, ';')) {
            clear();
            return false; // Ligne mal formée
        }

        try {
            int id = std::stoi(idStr);
            double price = std::stod(priceStr);
            int qty = std::stoi(qtyStr);
            addItem(id, name, price, qty);
        } catch (...) {
            clear();
            return false; // Erreur de conversion numérique
        }
    }

    return true;
}