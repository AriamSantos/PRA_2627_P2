#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;                              // número de elementos
        int max;                            // número de cubetas
        ListLinked<TableEntry<V>>* table;   // array de listas (cubetas)

        // Función hash: suma de los ASCII de la clave, módulo max
        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < (int) key.length(); i++) {
                sum += int(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        void insert(std::string key, V value) override {
            int b = h(key);                                   // cubeta
            if (table[b].search(TableEntry<V>(key)) != -1) {  // ¿ya existe la clave?
                throw std::runtime_error("La clave ya existe");
            }
            table[b].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int b = h(key);
            int pos = table[b].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Clave no encontrada");
            }
            return table[b].get(pos).value;
        }

        V remove(std::string key) override {
            int b = h(key);
            int pos = table[b].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Clave no encontrada");
            }
            V value = table[b].remove(pos).value;
            n--;
            return value;
        }

        int entries() override {
            return n;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
            out << "==============" << std::endl << std::endl;
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==" << std::endl << std::endl;
                out << th.table[i] << std::endl << std::endl;
            }
            out << "==============";
            return out;
        }
};

#endif
