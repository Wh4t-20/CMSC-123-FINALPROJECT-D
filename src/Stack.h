#include "../Include/stack.h"
#include <algorithm>

template <typename T>
class ArrayStack : public Stack<T> {
private:
    T *a;
    int n;
    int capacity;

    void resize() {
        capacity = std::max(1, 2 * n);
        T *b = new T[capacity];
        for (int i = 0; i < n; i++) b[i] = a[i];
        delete[] a;
        a = b;
    }

public:
    ArrayStack() : n(0), capacity(1) {
        a = new T[capacity];
    }

    ~ArrayStack() { delete[] a; }

    void push(T x) override {
        if (n + 1 > capacity) resize();
        a[n++] = x;
    }

    T pop() override {
        T x = a[--n];
        if (capacity >= 3 * n) resize();
        return x;
    }

    int size() override { return n; }

    bool isEmpty() override { return n == 0; }
};