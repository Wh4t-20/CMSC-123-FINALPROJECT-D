#include "deque.h"
#include <algorithm>

template <typename T>
class MyArrayDeque : public Deque<T> {
private:
    T *a;
    int j; 
    int n;
    int capacity;

    void resize() {
        T *b = new T[std::max(1, 2 * (int)n)];
        for (int k = 0; k < (int)n; k++) {
            b[k] = a[(j + k) % capacity];
        }
        delete[] a;
        a = b;
        capacity = std::max(1, 2 * (int)n);
        j = 0;
    }

public:
    MyArrayDeque() : j(0), n(0), capacity(1) {
        a = new T[capacity];
    }

    ~MyArrayDeque() { delete[] a; }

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
        T x = a[j];
        j = (j + 1) % capacity;
        n--;
        if (capacity >= 3 * n) resize();
        return x;
    }

    T removeLast() override {
        T x = a[(j + n - 1) % capacity];
        n--;
        if (capacity >= 3 * n) resize();
        return x;
    }

    const T peekFirst() const override { return a[j]; }

    const T peekLast() const override { return a[(j + n - 1) % capacity]; }

    bool isEmpty() const override { return n == 0; }

    size_t size() const override { return (size_t)n; }

    void clear() override {
        n = 0;
        j = 0;
        resize();
    }
};