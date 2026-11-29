#include <gtest/gtest.h>
#include "../includes/boggle.hpp"
#include <fstream>

TEST(BoggleTest, Constructeurs) {
    // class Grid
    Grid<char> grid_defaut;
    EXPECT_EQ(grid_defaut.nb_height(), 4);
    EXPECT_EQ(grid_defaut.nb_width(), 4);

    for (size_t i = 0 ; i < grid_defaut.nb_width() ; i++){
        for (size_t j = 0 ; j < grid_defaut.nb_height() ; j++){
            char c = grid_defaut(i, j);
            EXPECT_GE(c, 'A');
            EXPECT_LE(c, 'Z');
        }
    }

    Grid<char> grid(6,6);
    EXPECT_EQ(grid.nb_height(), 6);
    EXPECT_EQ(grid.nb_width(), 6);

    Grid<char> grid_copie(grid_defaut);
    EXPECT_EQ(grid_copie.nb_height(), 4);
    EXPECT_EQ(grid_copie.nb_width(), 4);

    for (size_t i = 0 ; i < grid.nb_width() ; i++){
        for (size_t j = 0 ; j < grid.nb_height() ; j++){
            char c = grid(i, j);
            EXPECT_GE(c, 'A');
            EXPECT_LE(c, 'Z');
        }
    }

    for (size_t i = 0 ; i < grid_copie.nb_width() ; i++){
        for (size_t j = 0 ; j < grid_copie.nb_height() ; j++){
            char c_cop = grid_copie(i, j);
            char c_ori = grid_defaut(i, j);
            EXPECT_EQ(c_cop, c_ori);
            EXPECT_EQ(c_cop, c_ori);
        }
    }

    // class ltree
    ltree<char,26> dico;
    dico.add("chien");
    dico.add("chat");
    EXPECT_TRUE(dico.contains("chien"));
    EXPECT_TRUE(dico.contains("chat"));

    ltree<char,26> dico_copie(dico);
    EXPECT_TRUE(dico.contains("chien"));
    EXPECT_TRUE(dico.contains("chat"));

    dico.add("zebre");
    dico.add("tigre");

    ltree<char,26> dico_vide;
    dico_vide = dico;
    EXPECT_TRUE(dico.contains("chien"));
    EXPECT_TRUE(dico.contains("chat"));
    EXPECT_TRUE(dico.contains("zebre"));
    EXPECT_TRUE(dico.contains("tigre"));
}

TEST(BoggleTest, Operateurs) {
    Grid<char> grid_defaut;
    Grid<char> grid(4,4);

    //operateur egalite
    EXPECT_TRUE(grid_defaut == grid_defaut);

    //operateur affectation
    grid_defaut = grid;
    EXPECT_EQ(grid_defaut,grid);

    //operateur indexation
    grid(0,4) = 'X';
    EXPECT_EQ(grid(0,4), 'X');
}

TEST(BoggleTest, Dico) {
    ltree<char,26> dico;
    dico.loadFile("../dico_FRUTF.txt");
    EXPECT_TRUE(dico.contains("bonjour"));
    EXPECT_TRUE(dico.contains("hello"));
    EXPECT_TRUE(dico.contains("abaisselangue"));
}

TEST(BoggleTest, Boggle) {
    Grid<char> grid100x100(100,100);
    Boggle<char,26> boggle(grid100x100,"../dico_FRUTF.txt");
    std::set<std::string> resultats;
    resultats = boggle.findWords();
    if (resultats.empty()){
        std::cout << "c'est vide" << std::endl;
    }
    for (const std::string& mot : resultats) {
        std::cout << mot << std::endl;
    }
}

