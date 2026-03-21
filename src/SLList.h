#pragma once

#include <iostream>
#include "../Include/list.h"

template <typename T>
class SLList {
private:
    struct Node {
        T x;
        Node* next;
        Node(T x0) : x(x0), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int n;

public:
    SLList() : head(nullptr), tail(nullptr), n(0) {}

    ~SLList() {
        while (head != nullptr) {
            T x = head->x;
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void add(T x) {
        Node* u = new Node(x);
        if (n == 0) {
            head = u;
        } else {
            tail->next = u;
        }
        tail = u;
        n++;
    }

    T remove() {
        if (n == 0) return T(); 
        T x = head->x;
        Node* tmp = head;
        head = head->next;
        delete tmp;
        n--;
        if (n == 0) tail = nullptr;
        return x;
    }

    void push(T x) {
        Node* u = new Node(x);
        u->next = head;
        head = u;
        if (n == 0) tail = u;
        n++;
    }

    int size() const { return n; }
    bool isEmpty() const { return n == 0; }
};