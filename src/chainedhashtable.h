#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <functional>
#include <random>    
#include "../Include/uset.h"

template <typename T>
class ChainedHashTable : public UnorderedSet<T> {
private:
    size_t n; 
    size_t dimension;
    size_t random_mult; 
    
    static const size_t bits = sizeof(size_t) * 8;

    std::vector<std::vector<T>> chains; 

    size_t getHashIndex(const T& key) const {
        size_t hash_code = std::hash<T>{}(key);
        return (random_mult * hash_code) >> (bits - dimension);
    }

    void resize() {
        dimension++; 
        std::vector<std::vector<T>> old_chains = std::move(chains);
        chains.resize(1ULL << dimension); 
        
        for (const auto& chain : old_chains) {
            for (const auto& key : chain) {
                chains[getHashIndex(key)].push_back(key);
            }
        }
    }

public:
    ChainedHashTable(size_t initial_dimension = 3) {
        dimension = initial_dimension;
        n = 0;
        chains.resize(1ULL << dimension);

        random_mult = 11400714819323198485ull;     // used Knuth's multiplicative constant para mas fast

    }

    size_t size() const override {
        return n;
    }

    void add(const T& key) override {
        size_t index = getHashIndex(key);
        
        for (const T& item : chains[index]) {
            if (item == key) return;
        }

        if (n + 1 > chains.size()) {
            resize();
            index = getHashIndex(key);
        }

        chains[index].push_back(key);
        n++;
    }

    T remove(const T& key) override {
        size_t index = getHashIndex(key);
        auto it = std::find(chains[index].begin(), chains[index].end(), key);

        if (it != chains[index].end()) {
            T removed_item = *it;
            chains[index].erase(it);
            n--;
            return removed_item;
        }
        throw std::invalid_argument("Element not found");
    }

    T find(const T& key) const override {
        size_t index = getHashIndex(key);
        auto it = std::find(chains[index].begin(), chains[index].end(), key);
        
        if (it != chains[index].end()) {
            return *it;
        }
        throw std::invalid_argument("Element not found");
    }

    void display() const {
        for (size_t i = 0; i < chains.size(); i++) {
            std::cout << i;
            for (const T& key : chains[i]) {
                std::cout << " --> " << key;
            }
            std::cout << std::endl;
        }
    }
};