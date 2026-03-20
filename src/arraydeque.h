#pragma once
#include "../include/list.h"
#include <algorithm>
#include <stdexcept>

template <typename T>
class ArrayDeque : public List<T> {
private:
    T* a;
    size_t j;     
    size_t n;    
    size_t length; 

    void resize() {
        size_t newLength = std::max((size_t)1, 2 * n);
        T* b = new T[newLength];
        for (size_t k = 0; k < n; k++) {
            b[k] = a[(j + k) % length];
        }
        delete[] a;
        a = b;
        j = 0;
        length = newLength;
    }

public:
    ArrayDeque() : a(new T[1]), j(0), n(0), length(1) {}

    virtual ~ArrayDeque() { delete[] a; }

    void add(const size_t i, const T& x) override {
        if (i > n) throw std::out_of_range("Index out of bounds");
        if (n + 1 > length) resize();
        
        if (i < n / 2) { 
            j = (j == 0) ? length - 1 : j - 1;
            for (size_t k = 0; k < i; k++)
                a[(j + k) % length] = a[(j + k + 1) % length];
        } else { 
            for (size_t k = n; k > i; k--)
                a[(j + k) % length] = a[(j + k - 1) % length];
        }
        a[(j + i) % length] = x;
        n++;
    }

    T remove(const size_t i) override {
        if (i >= n) throw std::out_of_range("Index out of bounds");
        T x = a[(j + i) % length];
        if (i < n / 2) { 
            for (size_t k = i; k > 0; k--)
                a[(j + k) % length] = a[(j + k - 1) % length];
            j = (j + 1) % length;
        } else { 
            for (size_t k = i; k < n - 1; k++)
                a[(j + k) % length] = a[(j + k + 1) % length];
        }
        n--;
        if (length >= 3 * n) resize();
        return x;
    }

    T get(const size_t i) const override {
        if (i >= n) throw std::out_of_range("Index out of bounds");
        return a[(j + i) % length];
    }

    T set(const size_t i, const T& x) override {
        if (i >= n) throw std::out_of_range("Index out of bounds");
        T y = a[(j + i) % length];
        a[(j + i) % length] = x;
        return y;
    }

    size_t size() const override { return n; }
};