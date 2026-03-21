<div align="center">

# 📚 Mini Library of DSA for C++

### *A curated collection of core Data Structures and Algorithms implemented from scratch*

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Status](https://img.shields.io/badge/Status-In%20Progress-orange?style=for-the-badge)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg?style=for-the-badge)](https://www.gnu.org/licenses/gpl-3.0)

---

### 🔗 Quick Navigation
[About](#-about) • [Implementations](#-implementations) • [Usage](#-usage) • [Complexity](#-complexity-analysis) • [Contributors](#-contributors)

</div>

---

## 📖 About

This project is a **from-scratch implementation of fundamental data structures in C++**, built without relying on STL containers.  
It focuses on understanding how structures work internally using raw arrays, pointers, and custom logic.

---
 
## 📦 Data Structures

| 🧩 Structure | ⚙️ Implementation | 📁 File |
|-------------|------------------|--------|
| **Stack** | Array Stack | `src/Stack.h` |
| **Queue** | Singly Linked List | `src/SLList.h` |
| **Deque / List** | Array Deque | `src/Deque.h` |
| **List** | Doubly Linked List | `src/DLList.h` |
| **Priority Queue** | Meldable Heap | `src/MeldableHeap.h` |
| **Sorted Set** | Skip List | `src/SkipList.h` |
| **Sorted Set** | Red-Black Tree | `src/RedBlackTrees.h` |
| **Unsorted Set** | Chained Hash Table | `src/ChainedHashTable.h` |
| **Graph** | Adjacency Matrix | `src/AdjacencyMatrix.h` |
 
---

## 📑 Implementations

### ⛓️ Linear Data Structures
| Structure | Description |
|----------|------------|
| **Singly Linked List (SLList)** | Efficient head insertions and sequential traversal |
| **Doubly Linked List (DLList)** | Bi-directional traversal with tail optimization |
| **Array Stack** | FILO structure using dynamic array |
| **Array Deque** | Circular array with amortized **O(1)** front/back operations |

---

### 🌳 Trees & Graphs
| Structure | Description |
|----------|------------|
| **Red-Black Tree** | Self-balancing BST with guaranteed **O(log n)** operations |
| **Adjacency Matrix** | Graph representation ideal for dense graphs |

---

### 🔍 Search & Hashing
| Structure | Description |
|----------|------------|
| **Skip List** | Probabilistic alternative to balanced trees |
| **Chained Hash Table** | Collision handling via separate chaining |

---

## 📊 Complexity Analysis

| Structure | Key Operations | Complexity |
|----------|--------------|------------|
| Stack | Push / Pop | O(1) |
| Deque | Insert / Remove | O(1) amortized |
| Linked List | Access | O(n) |
| Red-Black Tree | Search / Insert | O(log n) |
| Hash Table | Access | O(1) average |

---

<div align="center">

## 👥 Contributors

| Contributor | Contributions |
|------------|--------------|
| **Carl Benedict Santillan** | Adjacency Matrix, Chained Hash Table |
| **Vince Antolihao** | Deque, Stack, Singly Linked List |
| **Kurt Pabalan** | Priority Queue, List, Sorted Set |

---

## 🙏 Acknowledgment

This project was developed as part of the **CMSC 123: Data Structures and Algorithms** course.

Special thanks to the faculty of the  
**University of the Philippines Cebu**  
for their guidance, support, and instruction throughout the course.

</div>
