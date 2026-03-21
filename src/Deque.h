#pragma once
#include "../Include/deque.h"
#include <algorithm>

template <typename T>
class MyArrayDeque : public Deque<T> {
private:
    T *a;
    int j; 
    int n;
    int capacity;

    void resize() {
        int oldCapacity = capacity;
        capacity = std::max(1, 2 * n);
        T *b = new T[capacity];
        
        for (int k = 0; k < n; k++) {
            b[k] = a[(j + k) % oldCapacity];
        }
        
        delete[] a;
        a = b;
        j = 0;
    }

public:
    MyArrayDeque() : j(0), n(0), capacity(1) {
        a = new T[capacity];
    }

    ~MyArrayDeque() { 
        delete[] a; 
    }

    void addFirst(const T& x) override {
        if (n + 1 > capacity) resize();
        j = (j == 0) ? capacity - 1 : j - 1;
        a[j] = x;
        n++;
    }

    void addLast(const T& x) override {
        if (n + 1 > capacity) resize();
        a[(j + n) % capacity] = x;
        n++;
    }

    T removeFirst() override {
        if (n == 0) return T();
        T x = a[j];
        j = (j + 1) % capacity;
        n--;
        if (capacity >= 3 * n && capacity > 1) resize();
        return x;
    }

    T removeLast() override {
        if (n == 0) return T();
        T x = a[(j + n - 1) % capacity];
        n--;
        if (capacity >= 3 * n && capacity > 1) resize();
        return x;
    }

    const T peekFirst() const override { 
        return (n > 0) ? a[j] : T(); 
    }

    const T peekLast() const override { 
        return (n > 0) ? a[(j + n - 1) % capacity] : T(); 
    }

    bool isEmpty() const override { return n == 0; }

    // NEW: Implementation of the contains method
    bool contains(const T& x) const override {
        for (int k = 0; k < n; k++) {
            if (a[(j + k) % capacity] == x) {
                return true;
            }
        }
        return false;
    }

    size_t size() const override { return (size_t)n; }

    void clear() override {
        delete[] a;
        n = 0;
        j = 0;
        capacity = 1;
        a = new T[capacity];
    }
};