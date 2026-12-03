#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
	    int n;
	    int max;
	    ListLinked<TableEntry<V>>* table;
	    int h(std::string key){
		    int suma = 0;
		    for(int i = 0;i<key.size();i++){
			    suma += int(key.at(i));
		    }
		    return suma%max;
	    }

    public:
	    HashTable(int size){
		    table = new ListLinked<TableEntry<V>>[size];
		    n = 0;
		    max = size;
	    }
	    ~HashTable(){
		    delete[] table;
	    }
	    int capacity(){
		    return max;
	    }
	    V operator[](std::string key){
		    return search(key);
	    }
	    friend std::ostream& operator<<(std::ostream &out,const HashTable<V> &th){
		    out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
		    out << "==============" << std::endl << std::endl;
		    for(int i = 0; i < th.max; i++){
			    out << "== Cubeta " << i << " ==" << std::endl << std::endl;
			    out << th.table[i] << std::endl << std::endl;
		    }
		    out << "==============" << std::endl;
		    return out;
	    }
	    void  insert(std::string key, V value) override {
		    int pos = h(key);
		    if(table[pos].search(TableEntry<V>(key)) != -1){
			    throw std::runtime_error("Key '"+ key + "' already exists!");
		    }
		    else{
			    table[pos].prepend(TableEntry<V>(key, value));
			    n++;
		    }
	    }
	    V  search(std::string key) override {
		    int pos = h(key);
		    int idx = table[pos].search(TableEntry<V>(key));
		    if(idx == -1){
			    throw std::runtime_error("Key '" + key + "' not found!");
		    }
		    return table[pos].get(idx).value;
	    }
	    V  remove(std::string key) override {
		    int pos = h(key);
		    int idx = table[pos].search(TableEntry<V>(key));
		    if(idx == -1){
			    throw std::runtime_error("Key '" + key + "' not found!");
		    }
		    V val = table[pos].get(idx).value;
		    table[pos].remove(idx);
		    n--;
		    return val;
	    }
	    int  entries() override {
		    return n;
	    }
};

#endif
