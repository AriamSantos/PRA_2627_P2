#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;                              // número de elementos
        int max;                            // número de cubetas
        ListLinked<TableEntry<V>>* table;   // array de listas

        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < (int) key.length(); i++)
