#include <iostream>
#include "../include/assocstrlist.hpp"
#include <cassert>


int main(int argc, char *argv[]) {
int a = 10, b = 20, c = 30, d = 40;

    std::cout << "=== 1. Test construction et add ===" << std::endl;
    Alist l1;

    l1.add("un", &a);
    l1.add("deux", &b);
    l1.add("trois", &c);
    assert(l1.l() == 3);
    std::cout << "l1 : " << l1 << std::endl;

    std::cout << "\n=== 2. Test operator[] (lecture/ecriture et const) ===" << std::endl;
    assert(*l1["deux"] == 20);
    *l1["deux"] = 25; // Modification via le pointeur retourné
    assert(b == 25);

    const Alist& l1_const = l1;
    assert(*l1_const["un"] == 10);
    std::cout << "l1 apres modif de 'deux' : " << l1 << std::endl;

    std::cout << "\n=== 3. Test exception Assocstrexception ===" << std::endl;
    try {
        l1["inexistant"];
        assert(false); // Ne doit pas passer ici
    } catch (const Assocstrexception& e) {
        std::cout << "Exception bien attrapee : " << e.what() << std::endl;
    }

    std::cout << "\n=== 4. Test operator== (commutativite) ===" << std::endl;
    assert(l1 == "trois");
    assert("trois" == l1);
    assert(!(l1 == "quatre"));
    assert(!("quatre" == l1));
    std::cout << "Tests de presence OK" << std::endl;

    std::cout << "\n=== 5. Test remove et operator-= ===" << std::endl;
    l1.remove("inexistant"); // Ne doit rien faire ni planter
    assert(l1.l() == 3);

    l1.remove("deux"); // Suppression au milieu
    assert(l1.l() == 2);
    assert(!(l1 == "deux"));

    l1 -= "trois"; // Suppression en tete
    assert(l1.l() == 1);
    std::cout << "l1 apres suppressions : " << l1 << std::endl;

    std::cout << "\n=== 6. Test operator+=, operator+ et operator- ===" << std::endl;
    l1 += Pair{"deux", &b};
    Alist l2 = l1 + Pair{"quatre", &d};
    assert(l1.l() == 2); // l1 n'a pas ete modifie par +
    assert(l2.l() == 3);
    std::cout << "l1 : " << l1 << std::endl;
    std::cout << "l2 (l1 + quatre) : " << l2 << std::endl;

    Alist l3 = l2 - "un";
    assert(l2.l() == 3); // l2 n'a pas ete modifie par -
    assert(l3.l() == 2);
    std::cout << "l3 (l2 - un) : " << l3 << std::endl;

    std::cout << "\n=== 7. Test Forme canonique (Copie et Affectation) ===" << std::endl;
    Alist l_copie(l2);
    l_copie.remove("quatre");
    assert(l2 == "quatre");        // l2 est intact (copie profonde validee)
    assert(!(l_copie == "quatre"));

    Alist l_aff;
    l_aff.add("temp", &a);
    l_aff = l2;
    l_aff = l_aff; // Test auto-affectation
    assert(l_aff.l() == 3);
    assert(l_aff == "quatre");
    std::cout << "Copie profonde et operator= OK" << std::endl;

    std::cout << "\n=== 8. Test Iterateur (manuelle et range-based for) ===" << std::endl;
    std::cout << "Parcours manuel : ";
    for (Alist::Alist_it it = l2.begin(); it != l2.end(); ++it) {
        std::cout << "(" << *it << ") ";
    }
    std::cout << std::endl;

    // Test dereferencement end()
    try {
        Alist::Alist_it it_end = l2.end();
        *it_end;
        assert(false);
    } catch (const Assocstrexception& e) {
        std::cout << "Exception end() bien attrapee : " << e.what() << std::endl;
    }

    std::cout << "\nTOUS LES TESTS SONT PASSES AVEC SUCCES !" << std::endl;
    return 0;
}