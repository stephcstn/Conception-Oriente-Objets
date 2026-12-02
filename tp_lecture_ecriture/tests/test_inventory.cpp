#include "inventory.hpp"
#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>

class InventoryTest : public ::testing::Test {
protected:
    InventoryManager inv;
    const std::string txtFile = "test_inv.csv";
    const std::string binFile = "test_inv.bin";

    void SetUp() override {
        inv.addItem(1, "Clavier Mecanique", 89.99, 12);
        inv.addItem(2, "Souris Sans Fil", 45.50, 30);
        inv.addItem(3, "Ecran 27 Pouces", 249.00, 5);
    }

    void TearDown() override {
        std::remove(txtFile.c_str());
        std::remove(binFile.c_str());
    }
};

TEST_F(InventoryTest, SaveAndLoadTextNominal) {
    ASSERT_TRUE(inv.saveToText(txtFile));

    InventoryManager loaded;
    ASSERT_TRUE(loaded.loadFromText(txtFile));
    ASSERT_EQ(loaded.size(), 3u);

    const ItemNode* first = loaded.getHead();
    EXPECT_EQ(first->data.id, 1);
    EXPECT_EQ(first->data.name, "Clavier Mecanique");
    EXPECT_DOUBLE_EQ(first->data.price, 89.99);
    EXPECT_EQ(first->data.quantity, 12);

    const ItemNode* second = first->next;
    EXPECT_EQ(second->data.name, "Souris Sans Fil");
}

TEST_F(InventoryTest, LoadTextCorruptedFileFailsCleanly) {
    std::ofstream bad(txtFile);
    bad << "1;Clavier;pas_un_prix;10\n";
    bad.close();

    InventoryManager loaded;
    EXPECT_FALSE(loaded.loadFromText(txtFile));
    EXPECT_EQ(loaded.size(), 0u);
}

TEST_F(InventoryTest, SaveAndLoadBinaryNominal) {
    InventoryManager loaded;
    ASSERT_EQ(loaded.size(), 3u);

    const ItemNode* third = loaded.getHead()->next->next;
    EXPECT_EQ(third->data.id, 3);
    EXPECT_EQ(third->data.name, "Ecran 27 Pouces");
    EXPECT_DOUBLE_EQ(third->data.price, 249.00);
    EXPECT_EQ(third->data.quantity, 5);
}

TEST_F(InventoryTest, NonExistentFileReturnsFalse) {
    InventoryManager loaded;
    EXPECT_FALSE(loaded.loadFromText("fichier_inexistant.csv"));
}