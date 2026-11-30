#include <cstddef>
#include <ostream>
#include <iostream>
#pragma once

template <typename T>

class mllist {
private:
    T car;
    mllist<T>* cdr;
    size_t lenght;

public:
    mllist()  : car(), cdr(nullptr) , lenght(0) {
    }

    mllist(const T &val) : car(val), cdr(new mllist<T>()) , lenght(1){
    }

    mllist(const T &val, const mllist<T> &suite)
    : car(val),
      cdr(new mllist<T>(suite)),
      lenght(suite.lenght + 1){
    }

    mllist(const mllist<T> &rhs)
        : car(rhs.car),
          cdr(rhs.cdr != nullptr ? new mllist<T>(*rhs.cdr) : nullptr),
          lenght(rhs.lenght) {
    }

    ~mllist(){
        delete cdr;
    }

    const T getCar() const{
        return car;
    }

    size_t count() const { return lenght; }

    bool isEmpty() const{
        if (cdr == nullptr){
            return true;
        }
        return false;
    }

    mllist<T>& getCdr() { 
        return *cdr; 
    }

    const mllist<T>& getCdr() const{ 
        return *cdr; 
    }

    mllist<T>& operator=(const mllist<T> &rhs){
        if (this == &rhs){
            return *this;
        }

        mllist<T> *cdr_tmp = (rhs.cdr != nullptr) ? new mllist<T>(*rhs.cdr) : nullptr;

        delete cdr;

        cdr = cdr_tmp;
        car = rhs.getCar();
        lenght = rhs.count();

        return *this;
    }

    bool operator==(const mllist<T> &rhs) const {
    if (this == &rhs) {
        return true;
    }

    if (lenght != rhs.lenght) {
        return false;
    }

    const mllist<T> *current_this = this;
    const mllist<T> *current_rhs = &rhs;

    for (size_t i = 0; i < lenght; i++) {
        if (current_this->getCar() != current_rhs->getCar()) {
            return false;
        }
        current_this = &(current_this->getCdr());
        current_rhs = &(current_rhs->getCdr());
    }

    return true;
}

    mllist<T> operator+(const T &rhs) const {
        return mllist<T>(rhs, *this);
    }

    mllist<T> operator-(const T &rhs) const {
        if (lenght == 0) {
            return mllist<T>();
        }
        if (car == rhs) {
            return getCdr() - rhs;
        }
        return mllist<T>(car, getCdr() - rhs);
    }

    int search(const T el) const{
        int index = 0;
        const mllist<T> *current = this;
        while (current->count() > 0){
            if (current->getCar() == el) {
                return index;
            }
            index++;
            current = &(current->getCdr());
        }
        return -1;
    }

    mllist<T> operator+(const mllist<T> &rhs) const {
        if (count() == 0) {
            return rhs;
        }
        if (rhs.count() == 0) {
            return *this;
        }
            return mllist<T>(car, getCdr() + rhs);
    }

    mllist<T> unionList(const mllist<T> &rhs) const {
        if (count() == 0) {
            if (rhs.count() == 0) {
                return rhs;
            }
            if (rhs.getCdr().search(rhs.getCar()) != -1) {
                return unionList(rhs.getCdr());
            }
            return mllist<T>(rhs.getCar(), unionList(rhs.getCdr()));
        }

        // Ignorer getCar() s'il apparaît plus loin dans *this OU dans rhs
        if (getCdr().search(getCar()) != -1 || rhs.search(getCar()) != -1) {
            return getCdr().unionList(rhs);
        }
        return mllist<T>(getCar(), getCdr().unionList(rhs));
    }

    class mllist_it{
        private:
        const mllist<T> *current;

        public:
        mllist_it():current(nullptr){};
        mllist_it(const mllist<T> *rhs):current(rhs){};

        mllist_it& operator++(){
            if (current != nullptr){
                current = &(current->getCdr());
            }
            return *this;
        }

        const T operator*() const{
            return current->getCar();
        }

        bool operator!=(const mllist_it &rhs) const{
            return current != rhs.current;
        }

        bool operator==(const mllist_it &rhs) const{
            return current == rhs.current;
        }

        void print(){
        if (current != nullptr){
            if (current->isEmpty()){
                std::cout << "On est sur le dernier element" << std::endl;
            } else {
                std::cout << "On itere sur : " << current->getCar() <<std::endl;
            }
        } else{
            return;
        }
        }
    };

    mllist_it begin() const {
        if (isEmpty()) {
            return end();
        }
        return mllist_it(this);
    }

    mllist_it end() const{
        return mllist_it(nullptr);
    }
};

template <typename T>
std::ostream& operator<<(std::ostream &os, const mllist<T> &list) {
    if (list.count() == 0) {
        return os << "[]";
    }
    os << "[";
    const mllist<T>* current = &list;

    while (current->count() > 1){
        os << current->getCar();
        os << " , ";
        current = &(current->getCdr());
    }
    os << current->getCar();
    os << "]";
    return os;
}