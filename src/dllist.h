#pragma once
#include "list.h"
#include <stdexcept>

template <typename T>
class DLList : public List<T> {
private:
    struct Node {
        T x;
        Node *prev, *next;
    };
    Node dummy;
    size_t n;

    Node* getNode(size_t i) const {
        Node* p;
        if (i < n / 2) {
            p = dummy.next;
            for (size_t j = 0; j < i; j++) p = p->next;
        } else {
            p = const_cast<Node*>(&dummy);
            for (size_t j = n; j > i; j--) p = p->prev;
        }
        return p;
    }

public:
    DLList() : n(0) {
        dummy.next = &dummy;
        dummy.prev = &dummy;
    }

    virtual ~DLList() {
        Node* curr = dummy.next;
        while (curr != &dummy) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    void add(const size_t i, const T& x) override {
        if (i > n) throw std::out_of_range("Index out of bounds");
        Node* w = getNode(i);
        Node* u = new Node{x, w->prev, w};
        u->prev->next = u;
        u->next->prev = u;
        n++;
    }

    T remove(const size_t i) override {
        if (i >= n) throw std::out_of_range("Index out of bounds");
        Node* w = getNode(i);
        T x = w->x;
        w->prev->next = w->next;
        w->next->prev = w->prev;
        delete w;
        n--;
        return x;
    }

    T get(const size_t i) const override {
        if (i >= n) throw std::out_of_range("Index out of bounds");
        return getNode(i)->x;
    }

    T set(const size_t i, const T& x) override {
        if (i >= n) throw std::out_of_range("Index out of bounds");
        Node* u = getNode(i);
        T y = u->x;
        u->x = x;
        return y;
    }

    size_t size() const override { return n; }
};