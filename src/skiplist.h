#pragma once
#include "sset.h"
#include <vector>
#include <random>
#include <algorithm>

template <typename T>
class Skiplist : public SortedSet<T> {
private:
    struct Node {
        T x;
        std::vector<Node*> next;
        Node(T val, int h) : x(val), next(h, nullptr) {}
    };

    Node* sentinel;
    int maxLevel;
    size_t n;
    std::mt19937 rng;

    int pickHeight() {
        int h = 1;
        std::uniform_int_distribution<int> dist(0, 1);
        while (dist(rng) == 1 && h < 32) h++;
        return h;
    }

public:
    Skiplist() : n(0), rng(std::random_device{}()) {
        sentinel = new Node(T(), 32); 
        maxLevel = 1;
    }

    ~Skiplist() {
        Node* u = sentinel;
        while (u != nullptr) {
            Node* next = u->next[0];
            delete u;
            u = next;
        }
    }

    T find(T x) override {
        Node* u = sentinel;
        for (int r = maxLevel - 1; r >= 0; r--) {
            while (u->next[r] != nullptr && u->next[r]->x < x)
                u = u->next[r];
        }
        u = u->next[0];
        return (u != nullptr && u->x == x) ? u->x : T();
    }

    bool add(T x) override {
        Node* u = sentinel;
        std::vector<Node*> stack(32, nullptr);
        for (int r = maxLevel - 1; r >= 0; r--) {
            while (u->next[r] != nullptr && u->next[r]->x < x) u = u->next[r];
            if (u->next[r] != nullptr && u->next[r]->x == x) return false; 
            stack[r] = u;
        }

        int h = pickHeight();
        while (h > maxLevel) {
            stack[maxLevel] = sentinel;
            maxLevel++;
        }

        Node* newNode = new Node(x, h);
        for (int i = 0; i < h; i++) {
            newNode->next[i] = stack[i]->next[i];
            stack[i]->next[i] = newNode;
        }
        n++;
        return true;
    }

    bool remove(T x) override {
        bool removed = false;
        Node* u = sentinel;
        for (int r = maxLevel - 1; r >= 0; r--) {
            while (u->next[r] != nullptr && u->next[r]->x < x) {
                u = u->next[r];
            }
            if (u->next[r] != nullptr && u->next[r]->x == x) {
                removed = true;
                Node* temp = u->next[r];
                u->next[r] = temp->next[r];
                if (r == 0) {
                    delete temp;
                    n--;
                }
            }
        }
        while (maxLevel > 1 && sentinel->next[maxLevel - 1] == nullptr) {
            maxLevel--;
        }
        return removed;
    }

    size_t size() const override { return n; }
};