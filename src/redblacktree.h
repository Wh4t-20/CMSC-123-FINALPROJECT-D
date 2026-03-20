#pragma once
#include "sset.h"

enum Color { RED, BLACK };

template <typename T>
class RedBlackTree : public SortedSet<T> {
private:
    struct Node {
        T x;
        Color color;
        Node *left, *right, *parent;
        Node(T val) : x(val), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node *root;
    Node *nil; 
    size_t n;

    void destroyRecursive(Node* u) {
        if (u != nil) {
            destroyRecursive(u->left);
            destroyRecursive(u->right);
            delete u;
        }
    }

    void rotateLeft(Node* u) {
        Node* w = u->right;
        u->right = w->left;
        if (w->left != nil) w->left->parent = u;
        w->parent = u->parent;
        if (u->parent == nil) root = w;
        else if (u == u->parent->left) u->parent->left = w;
        else u->parent->right = w;
        w->left = u;
        u->parent = w;
    }

    void rotateRight(Node* u) {
        Node* w = u->left;
        u->left = w->right;
        if (w->right != nil) w->right->parent = u;
        w->parent = u->parent;
        if (u->parent == nil) root = w;
        else if (u == u->parent->right) u->parent->right = w;
        else u->parent->left = w;
        w->right = u;
        u->parent = w;
    }

    void addFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else { 
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    // Case 3
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateRight(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

public:
    RedBlackTree() : n(0) {
        nil = new Node(T());
        nil->color = BLACK;
        nil->left = nil->right = nil;
        root = nil;
    }

    virtual ~RedBlackTree() {
        destroyRecursive(root);
        delete nil;
    }

    bool add(T x) override {
        Node* z = new Node(x);
        z->left = z->right = z->parent = nil;
    
        Node* y = nil;
        Node* x_ptr = root;

        while (x_ptr != nil) {
            y = x_ptr;
            if (x < x_ptr->x) x_ptr = x_ptr->left;
            else if (x > x_ptr->x) x_ptr = x_ptr->right;
            else { delete z; return false; }
        }

        z->parent = y;
        if (y == nil) root = z;
        else if (z->x < y->x) y->left = z;
        else y->right = z;

        addFixup(z);
        n++;
        return true;
    }

    T find(T x) override {
        Node* curr = root;
        while (curr != nil) {
            if (x < curr->x) curr = curr->left;
            else if (x > curr->x) curr = curr->right;
            else return curr->x;
        }
        return T(); 
    }

    bool remove(T x) override { return false; }

    size_t size() const override { return n; }
};