#include "../Include/queue.h"
#include <algorithm>

template <typename T>
class ArrayQueue : public PriorityQueue<T> {
private:
    T *a;
    int j; // index of next element to remove
    int n; // number of elements
    int capacity;

    void resize() {
        T *b = new T[std::max(1, 2 * n)];
        for (int k = 0; k < n; k++) {
            b[k] = a[(j + k) % capacity];
        }
        delete[] a;
        a = b;
        capacity = std::max(1, 2 * n);
        j = 0;
    }

public:
    ArrayQueue() : j(0), n(0), capacity(1) {
        a = new T[capacity];
    }

    ~ArrayQueue() { delete[] a; }

    void add(T x) override {
        if (n + 1 > capacity) resize();
        a[(j + n) % capacity] = x;
        n++;
    }

    T remove() override {
        T x = a[j];
        j = (j + 1) % capacity;
        n--;
        if (capacity >= 3 * n) resize();
        return x;
    }

    int size() override { return n; }
};