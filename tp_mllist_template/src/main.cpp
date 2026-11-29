#include <iostream>
#include "../include/mllist.hpp"
int main()
{
    mllist<int> list1;
    list1 = list1 + 3 + 2 + 1;

    std::cout << list1 << std::endl;

    mllist<int>::mllist_it it1 = list1.end();
    it1.print();

    // for (int i : list1 ){
    //     std::cout << i << std::endl;
    // }

    // std::cout << list1 << std::endl;

    return 0;
}