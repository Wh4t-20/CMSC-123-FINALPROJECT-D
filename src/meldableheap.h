#ifndef MELDABLEHEAP_H
#define MELDABLEHEAP_H

#include <iostream>
#include <random>
#include <stdexcept>
#include "queue.h"

template <typename T>
class MeldableHeap : public PriorityQueue<T> {
protected:
    struct Node {
        T x;
        Node *left, *right, *parent;
        Node (T val) : x(val), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node *r;
    int n;

    std::mt19937 rng;

    void clear(Node *u) {
        if (u == nullptr) return;
        clear(u->left);
        clear(u->right);
        delete u;
    }

    Node* merge(Node *h1, Node *h2) {
        if (h1 == nullptr) return h2;
        if (h2 == nullptr) return h1;

        if (h1->x > h2->x) std::swap(h1, h2);

        std::uniform_int_distribution<int> dist(0, 1);
        if (dist(rng) == 0) {
            h1->left = merge(h1->left, h2);
            if (h1->left) h1->left->parent = h1;
        } else {
            h1->right = merge(h1->right, h2);
            if (h1->right) h1->right->parent = h1;
        }
        return h1;
    }

public:
    MeldableHeap() : r(nullptr), n(0), rng(std::random_device{}()) {}

    ~MeldableHeap() {
        clear(r);
    }

    void add(T x) override {
        Node *u = new Node(x);
        r = merge(u, r);
        if (r) r->parent = nullptr;
        n++;
    }

    T remove() override {
        if (n == 0) throw std::runtime_error("Heap is empty");
        
        T x = r->x;
        Node *tmp = r;
        r = merge(r->left, r->right);
        if (r) r->parent = nullptr;
        
        delete tmp;
        n--;
        return x;
    }

    T peek() {
        if (n == 0) throw std::runtime_error("Heap is empty");
        return r->x;
    }

    int size() override { return n; }
    
    bool isEmpty() { return n == 0; }
};

#endif