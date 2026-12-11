<h1 align="center">📚 Data Structures & Algorithms in C++</h1>

<p align="center">
  Every core data structure and sorting algorithm, <b>implemented from scratch in C++</b> and documented function by function.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/Data%20Structures%20%26%20Algorithms-orange?style=for-the-badge" alt="Data Structures and Algorithms">
  <img src="https://img.shields.io/badge/PRs-welcome-success?style=for-the-badge" alt="PRs welcome">
</p>

---

## 📖 About

This repository is a complete, beginner-friendly collection of **Data Structures and Algorithms written in plain C++**, built the way a Data Structures course teaches them: raw pointers, manual memory management and simple classes, with the STL used only where it makes sense.

Every topic has its own folder with:

- 💻 **Clean source code** with short comments explaining each step
- 📝 **A detailed README** that documents every function with its purpose, code, time complexity and space complexity
- 📊 **Diagrams and traces** (ASCII) so the idea is visible, not just the code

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
 
| Topic | What it is | Docs |
|---|---|---|
| **Arrays** | Dynamic array: a resizable list of elements | [Arrays](Arrays) |
| **Linked Lists** | Nodes connected by pointers (singly and doubly linked) | [Linked Lists](Linked%20Lists) |
| **Stack** | Last In, First Out (LIFO) | [Stack](Stack) |
| **Queue** | First In, First Out (FIFO) | [Queue](Queue) |
 
### 🔹 Non-Linear Data Structures
 
| Topic | What it is | Docs |
|---|---|---|
| **Trees** | Hierarchical data: Binary Search Tree and self-balancing AVL | [Trees](Trees) |
| **Heap** | Complete tree in an array with max / min always on top | [Heap](Heap) |
| **Hash Maps** | Key to index lookup in `O(1)` average, with collision handling | [HashMaps](HashMaps) |
| **Graphs** | Vertices connected by edges (list and matrix) | [Graphs](Graphs) |
 
### 🔹 Also Included
 
| Topic | What it is | Docs |
|---|---|---|
| **Sorting** | 11 ways of arranging elements in order | [Sorting](Sorting) |
| **STL Reference** | Cheat sheets for ready-made C++ containers | [standard Template Library](standard%20Template%20Library) |
 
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
