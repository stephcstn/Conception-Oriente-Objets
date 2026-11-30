#include "mllist.hpp"
#include <iostream>
#include <string>
#include <cassert>

int main() {
    std::cout << "=== 1. Constructeurs et accesseurs ===" << std::endl;
    mllist<int> vide;
    assert(vide.isEmpty());
    assert(vide.count() == 0);
    std::cout << "Liste vide : " << vide << std::endl;

    mllist<int> l1(10); // [10]
    mllist<int> l2 = l1 + 20 + 30; // [30 , 20 , 10]
    assert(!l2.isEmpty());
    assert(l2.count() == 3);
    assert(l2.getCar() == 30);
    std::cout << "l2 : " << l2 << std::endl;

    std::cout << "\n=== 2. Copie profonde et operator= ===" << std::endl;
    mllist<int> l_copie(l2);
    assert(l_copie == l2);

    mllist<int> l_aff;
    l_aff = l2;
    l_aff = l_aff; // Auto-affectation
    assert(l_aff == l2);

    l_aff = vide; // Affectation d'une liste vide
    assert(l_aff.isEmpty());
    std::cout << "Copie et affectation OK" << std::endl;

    std::cout << "\n=== 3. Suppression (operator-) et recherche (search) ===" << std::endl;
    mllist<int> l_doublons = mllist<int>(10) + 20 + 10 + 30; // [30 , 10 , 20 , 10]
    assert(l_doublons.search(30) == 0);
    assert(l_doublons.search(20) == 2);
    assert(l_doublons.search(99) == -1);

    mllist<int> sans_10 = l_doublons - 10; // Retire toutes les occurrences de 10 -> [30 , 20]
    assert(sans_10.count() == 2);
    assert(sans_10.search(10) == -1);
    std::cout << "Apres - 10 : " << sans_10 << std::endl;

    std::cout << "\n=== 4. Concatenation (operator+) et unionList ===" << std::endl;
    mllist<int> a = mllist<int>(3) + 2 + 1; // [1 , 2 , 3]
    mllist<int> b = mllist<int>(4) + 3 + 2; // [2 , 3 , 4]

    mllist<int> concat = a + b; // [1 , 2 , 3 , 2 , 3 , 4]
    assert(concat.count() == 6);
    std::cout << "a + b : " << concat << std::endl;

    mllist<int> uni = a.unionList(b); // Ensemble sans doublons -> [1 , 2 , 3 , 4]
    assert(uni.count() == 4);
    std::cout << "unionList(a, b) : " << uni << std::endl;

    std::cout << "\n=== 5. Iterateur (boucle for et range-based for) ===" << std::endl;
    std::cout << "Parcours STL sur uni : ";
    int somme = 0;
    for (int val : uni) {
        std::cout << val << " ";
        somme += val;
    }
    assert(somme == 10);
    std::cout << "\nSomme = " << somme << std::endl;

    // Verification sur liste vide
    for (int val : vide) {
        (void)val;
        assert(false); // Ne doit pas entrer dans la boucle
    }

    std::cout << "\n=== 6. Test de genericite avec std::string ===" << std::endl;
    mllist<std::string> mots = mllist<std::string>("C++") + "en" + "Lisp";
    std::cout << "mllist<string> : " << mots << std::endl;
    assert(mots.search("en") == 1);

    std::cout << "\nTOUS LES TESTS SONT PASSES !" << std::endl;
    return 0;
}