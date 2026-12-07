#include <iostream>
#include "../include/article.hpp"
#include "../include/liste.hpp"
#include <cassert>


int main(int argc, char *argv[]) {
    double calculerTotalPanier(const list<article*>& panier){
        double res = 0.0;
        for (article* a : panier ){
            std::cout << *a << std::endl;
            res += a->calculerPrixTTC();
        }
        return res;
    }
    return 0;
}