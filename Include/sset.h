#pragma once
#include <cstddef>

template <typename T>

struct SortedSet {
    
    virtual bool add(T x) = 0;

    virtual bool remove(T x) = 0;   

    virtual T find(T x) = 0;        

    virtual size_t size() const = 0;

    virtual ~SortedSet() {}

};