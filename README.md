<h1 align="center">📚 Data Structures & Algorithms in C++</h1>

<p align="center">
  Every core data structure and sorting algorithm, <b>implemented from scratch in C++</b> and documented function by function.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Standard-C%2B%2B11%20and%20above-blue?style=for-the-badge" alt="C++11+">
  <img src="https://img.shields.io/badge/Topic-Data%20Structures-orange?style=for-the-badge" alt="Data Structures">
  <img src="https://img.shields.io/badge/Topic-Algorithms-red?style=for-the-badge" alt="Algorithms">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Sorting%20Algorithms-11-brightgreen?style=flat-square" alt="11 sorting algorithms">
  <img src="https://img.shields.io/badge/Data%20Structures-12%2B-brightgreen?style=flat-square" alt="12+ data structures">
  <img src="https://img.shields.io/badge/STL%20Notes-8-brightgreen?style=flat-square" alt="8 STL notes">
  <img src="https://img.shields.io/badge/Docs-README%20per%20topic-informational?style=flat-square" alt="README per topic">
  <img src="https://img.shields.io/badge/PRs-welcome-success?style=flat-square" alt="PRs welcome">
</p>

---

## 📖 About

This repository is a complete, beginner-friendly collection of **Data Structures and Algorithms written in plain C++**, built the way a Data Structures course teaches them: raw pointers, manual memory management and simple classes, with the STL used only where it makes sense.

Every topic has its own folder with:

- 💻 **Clean source code** with short comments explaining each step
- 📝 **A detailed README** that documents every function with its purpose, code, time complexity and space complexity
- 📊 **Diagrams and traces** (ASCII) so the idea is visible, not just the code

---

## 🗂️ Table of Contents

- [Repository Structure](#-repository-structure)
- [Topics at a Glance](#-topics-at-a-glance)
- [Complexity Quick Reference](#-complexity-quick-reference)
- [Suggested Learning Path](#-suggested-learning-path)
- [How to Compile and Run](#-how-to-compile-and-run)
- [Coding Style](#-coding-style)
- [Contributing](#-contributing)

---

## 📁 Repository Structure

```text
Data-Structures-and-Algorithms
│
├── Arrays/                      Dynamic array with sorting, rotation, searching
├── Linked Lists/
│   ├── 1-Singly Linked List/    Iterator, insert/delete, reverse, sort, rotate
│   └── 2-Doubly Linked List/    Forward and backward traversal, tail operations
├── Stack/
│   ├── Array Based/             Fixed-capacity stack on an array
│   ├── Node Based/              Stack on linked nodes
│   ├── Stack Operations/        Bracket validation, infix → postfix, postfix evaluation
│   └── Types of Stack/          Max Stack, Min Stack (O(1) getMax / getMin)
├── Queue/
│   ├── Array Based/             Circular queue
│   └── Node Based/              Queue with front and rear pointers
├── Trees/
│   ├── BST/                     Binary Search Tree
│   └── AVL/                     Self-balancing tree with rotations
├── Heap/                        Max Heap and Min Heap
├── HashMaps/                    Open Addressing and Separate Chaining
├── Graphs/                      Adjacency List, Adjacency Matrix, Weighted List
├── Sorting/                     11 sorting algorithms
└── standard Template Library/   STL cheat sheets (vector, list, stack, queue, ...)
```

---

## 🧩 Topics at a Glance

### 🔹 Linear Data Structures

| Topic | What is inside | Docs |
|---|---|---|
| **Arrays** | Dynamic array with `regrow()`, insertion, deletion, search, rotation, five sorts | [Arrays](Arrays) |
| **Singly Linked List** | Custom iterator, copy constructor, reverse, find middle, sorting, duplicate removal | [Singly Linked List](Linked%20Lists/1-Singly%20Linked%20List) |
| **Doubly Linked List** | Two-way traversal, insertion and deletion at any position | [Doubly Linked List](Linked%20Lists/2-Doubly%20Linked%20List) |
| **Stack (Array Based)** | `push`, `pop`, `top`, overflow and underflow checks | [Array Based Stack](Stack/Array%20Based) |
| **Stack (Node Based)** | Dynamic stack with no capacity limit | [Node Based Stack](Stack/Node%20Based) |
| **Stack Applications** | Bracket matching, infix to postfix, postfix evaluation | [Stack Operations](Stack/Stack%20Operations) |
| **Max / Min Stack** | Constant-time maximum and minimum with a helper stack | [Types of Stack](Stack/Types%20of%20Stack) |
| **Queue (Array Based)** | Circular queue | [Array Based Queue](Queue/Array%20Based) |
| **Queue (Node Based)** | Linked queue with `front` and `rear` | [Node Based Queue](Queue/Node%20Based) |

### 🔹 Non-Linear Data Structures

| Topic | What is inside | Docs |
|---|---|---|
| **Binary Search Tree** | Insert, search, delete, traversals | [BST](Trees/BST) |
| **AVL Tree** | Balance factor, LL / RR / LR / RL rotations | [AVL](Trees/AVL) |
| **Heap** | Max Heap and Min Heap with heapify | [Heap](Heap) |
| **Hash Maps** | Open addressing (linear probing, rehashing) and separate chaining | [HashMaps](HashMaps) |
| **Graphs** | Adjacency list / matrix / weighted list, BFS, DFS, cycle detection | [Graphs](Graphs) |

### 🔹 Algorithms

| Algorithm | Best | Average | Worst | Stable |
|---|---|---|---|---|
| Bubble Sort | `O(n)` | `O(n²)` | `O(n²)` | ✅ |
| Selection Sort | `O(n²)` | `O(n²)` | `O(n²)` | ❌ |
| Insertion Sort | `O(n)` | `O(n²)` | `O(n²)` | ✅ |
| Shell Sort | `O(n log n)` | depends on gaps | `O(n²)` | ❌ |
| Merge Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | ✅ |
| Quick Sort | `O(n log n)` | `O(n log n)` | `O(n²)` | ❌ |
| Heap Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | ❌ |
| Counting Sort | `O(n + k)` | `O(n + k)` | `O(n + k)` | version dependent |
| Bucket Sort | `O(n + k)` | `O(n + k)` | `O(n²)` | ✅ |
| Radix Sort | `O(d(n + b))` | `O(d(n + b))` | `O(d(n + b))` | ✅ |
| Tim Sort | `O(n)` | `O(n log n)` | `O(n log n)` | ✅ |

Full explanations, traces and code: [Sorting](Sorting).

### 🔹 STL Reference

Short cheat sheets for the library containers: `vector`, `list`, `forward_list`, `stack`, `queue`, `priority_queue`, `unordered_map` and `utility`. See [standard Template Library](standard%20Template%20Library).

---

## ⏱️ Complexity Quick Reference

| Structure | Access | Search | Insert | Delete |
|---|---|---|---|---|
| Array | `O(1)` | `O(n)` | `O(n)` | `O(n)` |
| Singly / Doubly Linked List | `O(n)` | `O(n)` | `O(1)` at head | `O(1)` at head |
| Stack | `O(n)` | `O(n)` | `O(1)` | `O(1)` |
| Queue | `O(n)` | `O(n)` | `O(1)` | `O(1)` |
| Binary Search Tree | - | `O(h)` | `O(h)` | `O(h)` |
| AVL Tree | - | `O(log n)` | `O(log n)` | `O(log n)` |
| Heap | `O(1)` top | `O(n)` | `O(log n)` | `O(log n)` |
| Hash Table | - | `O(1)` avg | `O(1)` avg | `O(1)` avg |

`h` is the height of the tree: `O(n)` for a skewed BST, `O(log n)` when balanced.

---
 
## 🤝 Contributing
 
Contributions are welcome:
 
1. Fork the repository
2. Create a branch: `git checkout -b feature/new-algorithm`
3. Add your code in the matching folder, with a README in the same style as the existing ones
4. Commit and push your branch, then open a Pull Request
 
Ideas for new additions: Dijkstra, Prim, Kruskal, topological sort, Red-Black tree, Trie, Segment tree, Disjoint Set (Union-Find).
 
---
 
<p align="center">
  Built with ❤️ by <a href="https://github.com/Syntrojex"><b>Syntrojex</b></a> (Muhammad Mustafa)
</p>
