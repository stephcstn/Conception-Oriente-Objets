#include <iostream>
#include "../include/vehicule.hpp"
#include "../include/tableau.hpp"
#include <cassert>

double calculerRecettePeage(Vecteur<Vehicule*>& flotte){
    double res = 0.0;
    for (Vehicule* v : flotte){
        std::cout << *v;
        res += v->calculerCoutPeage(); 
    }
    return res;
}


int main(int argc, char *argv[]) {
    
    return 0;
}