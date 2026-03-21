#pragma once
#include <cstddef>

template <typename T>
struct UnorderedSet{    
    virtual size_t size()  = 0;

    virtual void add(const T& x)  = 0;
    
    virtual T remove(const T& x)  = 0;
    
    virtual T find(const T& x)  = 0;

    virtual ~UnorderedSet() = default;
    
};