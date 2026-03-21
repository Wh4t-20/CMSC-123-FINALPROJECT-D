#pragma once
#include <cstddef>

template <typename T>
struct UnorderedSet {
    virtual ~UnorderedSet() {}

    virtual size_t size() const = 0;
    virtual void add(const T& x) = 0;
    virtual T remove(const T& x) = 0;
    virtual T find(const T& x) const = 0;
};