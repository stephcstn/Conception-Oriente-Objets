#include <iostream>
#include <list>
#include <chrono>
#include "liste.hpp"

int main() {
    // =========================================================
    // TEST FONCTIONNEL & CONCURRENCE (Exercice 3)
    // =========================================================
    std::cout << "=== TEST ITERATEURS & CONCURRENCE ===\n";
    liste ma_liste;
    ma_liste.add(10);
    ma_liste.add(20);
    ma_liste.add(30);

    // Deux itérateurs simultanés
    liste::liste_it it1 = ma_liste.iterator();
    liste::liste_it it2 = ma_liste.iterator();

    std::cout << "it1 lit : " << it1.next() << "\n"; // 10
    std::cout << "it2 lit : " << it2.next() << "\n"; // 10

    // Modification concurrente pendant l'itération
    std::cout << "-> Ajout de 40 dans la liste pendant le parcours...\n";
    ma_liste.add(40);

    if (!it1.hasNext()) {
        std::cout << "it1 a bien detecte l'invalidation (hasNext == false).\n";
    }
    int val_err = it1.next(); // Affiche le message d'erreur et renvoie 0 (NULL)
    std::cout << "Valeur retournee apres erreur : " << val_err << "\n\n";


    // =========================================================
    // ÉTUDE DE PERFORMANCES (Exercice 4)
    // =========================================================
    const size_t N = 50000;
    std::cout << "=== BENCHMARK SUR " << N << " ELEMENTS ===\n";

    liste custom_list;
    std::list<int> stl_list;

    // 1. Temps d'ajout : liste vs std::list
    auto start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        custom_list.add(static_cast<int>(i));
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto dur_add_custom = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        stl_list.push_back(static_cast<int>(i));
    }
    end = std::chrono::high_resolution_clock::now();
    auto dur_add_stl = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "[Ajout] Notre liste  : " << dur_add_custom << "\n";
    std::cout << "[Ajout] std::list    : " << dur_add_stl    << "\n\n";

    // 2. Temps de parcours : Itérateur vs std::list::iterator vs get(i)
    long long sum = 0;

    // A. Parcours avec notre itérateur (liste_it)
    start = std::chrono::high_resolution_clock::now();
    liste::liste_it it = custom_list.iterator();
    while (it.hasNext()) {
        sum += it.next();
    }
    end = std::chrono::high_resolution_clock::now();
    auto dur_iter_custom = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    // B. Parcours avec itérateur STL (std::list)
    start = std::chrono::high_resolution_clock::now();
    for (std::list<int>::const_iterator stl_it = stl_list.begin(); stl_it != stl_list.end(); ++stl_it) {
        sum += *stl_it;
    }
    end = std::chrono::high_resolution_clock::now();
    auto dur_iter_stl = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    // C. Parcours classique avec get(i)
    start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < custom_list.size(); ++i) {
        sum += custom_list.get(i);
    }
    end = std::chrono::high_resolution_clock::now();
    auto dur_get_custom = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "[Parcours] Notre iterateur (liste_it) : " << dur_iter_custom << "\n";
    std::cout << "[Parcours] Iterateur std::list        : " << dur_iter_stl    << "\n";
    std::cout << "[Parcours] Acces classique get(i)     : " << dur_get_custom  << "\n";
    std::cout << "(Somme de controle : " << sum << ")\n";

    return 0;
}