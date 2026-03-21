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

### ArrayDeque
 
| Operation | Time Complexity |
|---|---|
| `get(i)` / `set(i, x)` | O(1) |
| `addFirst(x)` / `addLast(x)` | O(1) amortized |
| `removeFirst()` / `removeLast()` | O(1) amortized |
| `add(i, x)` / `remove(i)` | O(1 + min(i, n−i)) |
 
### MeldableHeap
 
| Operation | Time Complexity |
|---|---|
| `add(x)` | O(log n) expected |
| `remove()` | O(log n) expected |
| `remove(Node* u)` | O(log n) expected |
| `absorb(other)` | O(log n) expected |
| `peek()` | O(1) |
| `merge(h1, h2)` | O(log n) expected |
 
### ArrayStack
 
| Operation | Time Complexity |
|---|---|
| `push(x)` | O(1) amortized |
| `pop()` | O(1) |
| `peek()` | O(1) |
 
### SLListQueue
 
| Operation | Time Complexity |
|---|---|
| `enqueue(x)` | O(1) |
| `dequeue()` | O(1) |
| `front()` | O(1) |
 
### DLList
 
| Operation | Time Complexity |
|---|---|
| `get(i)` / `set(i, x)` | O(1 + min(i, n−i)) |
| `add(i, x)` / `remove(i)` | O(1 + min(i, n−i)) |
 
### SkipList
 
| Operation | Time Complexity |
|---|---|
| `add(x)` | O(log n) expected |
| `remove(x)` | O(log n) expected |
| `contains(x)` | O(log n) expected |
 
### RedBlackTree
 
| Operation | Time Complexity |
|---|---|
| `insertValue(x)` | O(log n) |
| `hasEdge(u, v)` | O(1) |
| `neighbours(u)` | O(1) |
 
### ChainedHashTable
 
| Operation | Time Complexity |
|---|---|
| `add(x)` | O(1) expected |
| `remove(x)` | O(1) expected |
| `contains(x)` | O(1) expected |
 
### AdjacencyMatrix
 
| Operation | Time Complexity |
|---|---|
| `hasEdge(u, v)` | O(1) |
| `addEdge(u, v)` | O(1) |
| `removeEdge(u, v)` | O(1) |

---
 
## Benchmarks
 
Benchmarks measure the time taken for large-scale operations on each data structure. Results are in milliseconds. To run benchmarks yourself:
 
```bash
g++ benchmark.cpp -o <implementation name> && ./<implementation exe>
```
 
| Structure | Operation | Count | Time (ms) |
|---|---|---|---|
| ArrayStack | Push + Pop | 100,000 | 4.1793 |
| ArrayDeque | AddLast + RemoveFirst | 100,000 | 5.7922 |
| SLListQueue | Enqueue + Dequeue | 100,000 | 11.6899 |
| ChainedHashTable | Insert | 1,000,000 | 190 |
| ChainedHashTable | Search | 1,000,000 | 40 |
| ChainedHashTable | Delete | 1,000,000 | 40 |
| adjacentMatrix | addEdge | 1,000,000 | 59.50 |
| adjacentMatrix | removeEdge | 1,000,000 | 36.85 |
| adjacentMatrix | checkEdge | 1,000,000 | 37.17 |
| DLList | Head Add + Head Remove | 10,000 | 1.1600 |
| SkipList | Insert | 10,000 | 11.1054 |
| MeldableHeap | Add + Remove | 10,000 | 13.2600 |
| RedBlackTree | Balanced Insert | 10,000 | 3.4716 |
| AdjacencyMatrix | AddEdge | 1,000 | 0.0792 |
 
> Benchmarks will be updated once all implementations are finalized.
 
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

Special thanks to **Sir Eli Tan**, our instructor, for his guidance and support throughout the course.

**University of the Philippines Cebu**  
for providing the academic foundation and environment that made this project possible.
</div>
