<h1 align="center">Standard Template Library (STL)</h1>

Quick-reference notes for the **C++ STL containers and helpers** used throughout this repository and in competitive programming. Each file covers one container: declaration, element access, insertion, removal, traversal, common mistakes and a complexity cheat sheet.

---

## 📌 Overview

The STL gives ready-made, well-tested data structures so you do not have to write them from scratch. This repository first builds many of them manually (arrays, linked lists, stacks, queues, heaps, hash tables) and these notes show how to use the library versions.

```text
STL
├── Sequence containers   →  vector, list, forward_list
├── Container adapters    →  stack, queue, priority_queue
├── Associative (hashed)  →  unordered_map
└── Utilities             →  pair, make_pair, swap, move
```

```text
Which container? (start here)

Need index access / default choice ........ vector
Insert & erase a lot in the middle ........ list (or forward_list if one direction is enough)
Last In, First Out ........................ stack
First In, First Out ....................... queue
Always need the biggest / smallest ........ priority_queue
Look up a value by key .................... unordered_map
Store two related values together ......... pair  (utility)
```

---

# 1. Contents

| File | Container | What it is | Header |
|---|---|---|---|
| [vector.md](vector.md) | `std::vector` | Dynamic array that manages its own size | `<vector>` |
| [list.md](list.md) | `std::list` | Doubly linked list (each node has previous and next) | `<list>` |
| [forward_list.md](forward_list.md) | `std::forward_list` | Singly linked list (each node has only next) | `<forward_list>` |
| [stack.md](stack.md) | `std::stack` | LIFO (Last In, First Out) container adapter | `<stack>` |
| [queue.md](queue.md) | `std::queue` | FIFO (First In, First Out) container adapter | `<queue>` |
| [priority_queue.md](priority_queue.md) | `std::priority_queue` | Heap-based adapter, max heap by default | `<queue>` |
| [unordered_map.md](unordered_map.md) | `std::unordered_map` | Hash-based key-value storage with unique keys | `<unordered_map>` |
| [utility.md](utility.md) | `std::utility` | Helpers such as `pair`, `make_pair`, `swap`, `move` | `<utility>` |

---

# 2. Container Summaries

<details>
<summary><b>vector</b> — Dynamic array</summary>
<br>

```cpp
#include <vector>
vector<int> v;
v.push_back(10);       // add at the end
cout << v[0];          // index access
v.pop_back();          // remove the last element
```

- Stored in **contiguous memory**, so index access is `O(1)` and iteration is cache friendly.
- `push_back` is amortized `O(1)`; when the capacity is full the vector grows and copies its elements.
- `erase()` and middle `insert()` shift elements: `O(n)`.
- `[]` is unchecked; `at()` throws `out_of_range`.
- Use it as the **default container**.

</details>

---

<details>
<summary><b>list</b> — Doubly linked list</summary>
<br>

```cpp
#include <list>
list<int> l;
l.push_back(10);
l.push_front(5);
l.remove(10);          // removes every element equal to 10
l.sort();              // member function, not std::sort
```

- Insert / erase at a known iterator is `O(1)`.
- **No `[]` / index access**; reaching the k-th element is `O(k)`.
- Bidirectional iterators (`rbegin()`, `rend()` available).
- Sort with the member `l.sort()`, because `std::sort` needs random-access iterators.
- Uses extra memory for the two pointers per node.

</details>

---

<details>
<summary><b>forward_list</b> — Singly linked list</summary>
<br>

```cpp
#include <forward_list>
forward_list<int> fl;
fl.push_front(10);
fl.insert_after(fl.before_begin(), 5);   // insert at the very front
fl.erase_after(fl.before_begin());       // erase the first element
```

- Each node only knows the next node, so it is the **smallest** list in memory.
- Operations are `*_after`, because a singly linked node cannot reach its previous node.
- No `size()`, no `back()`, no `push_back()`.
- `before_begin()` is the iterator in front of the first element.

</details>

---

<details>
<summary><b>stack</b> — LIFO adapter</summary>
<br>

```cpp
#include <stack>
stack<int> st;
st.push(10);
st.push(20);
cout << st.top();      // 20
st.pop();              // removes 20, returns nothing
```

- Only the **top** is accessible; there are no iterators.
- `pop()` does not return the value: read it with `top()` first.
- Calling `top()` or `pop()` on an empty stack is **undefined behaviour**; check `empty()`.
- Built on `deque` by default.

</details>

---

<details>
<summary><b>queue</b> — FIFO adapter</summary>
<br>

```cpp
#include <queue>
queue<int> q;
q.push(10);
q.push(20);
cout << q.front();     // 10
cout << q.back();      // 20
q.pop();               // removes 10
```

- Insert at the **back**, remove from the **front**.
- `front()` and `back()` read the ends, and `pop()` returns nothing.
- Empty queue + `front()` / `pop()` is undefined behaviour.
- The standard tool for BFS (see `Graphs/`).

</details>

---

<details>
<summary><b>priority_queue</b> — Heap adapter</summary>
<br>

```cpp
#include <queue>
priority_queue<int> maxHeap;                              // largest on top (default)
priority_queue<int, vector<int>, greater<int>> minHeap;   // smallest on top

maxHeap.push(5);
maxHeap.push(20);
cout << maxHeap.top();   // 20
maxHeap.pop();
```

- `top()` is `O(1)`, `push()` and `pop()` are `O(log n)`.
- Elements are **not** fully sorted; only the top is guaranteed.
- Not iterable; empty it with `top()` + `pop()` in a loop.
- The library equivalent of the hand-written Max Heap / Min Heap in `Heap/`.

</details>

---

<details>
<summary><b>unordered_map</b> — Hash table</summary>
<br>

```cpp
#include <unordered_map>
unordered_map<string, int> freq;
freq["apple"]++;                       // inserts with 0, then increments
if (freq.find("apple") != freq.end())
    cout << freq["apple"];
freq.erase("apple");
```

- Keys are **unique**; elements are in no particular order.
- `operator[]` **creates** a missing key with a default value; use `find()`, `count()` or `at()` to look up without inserting.
- Average `O(1)` for insert, find and erase; worst case `O(n)` when many keys collide.
- Perfect for **frequency counting**.
- The library equivalent of `HashMaps/`.

</details>

---

<details>
<summary><b>utility</b> — pair, make_pair, swap, move</summary>
<br>

```cpp
#include <utility>
pair<int, string> p = make_pair(1, "Ali");
cout << p.first << " " << p.second;

int a = 5, b = 10;
swap(a, b);                            // a = 10, b = 5
```

- `pair` stores two values: `first` and `second`.
- Pairs compare **lexicographically** (by `first`, then `second`), so `vector<pair<int,int>>` sorts out of the box.
- `std::move` turns a value into an rvalue so its resources can be transferred instead of copied.
- Used inside the weighted graph in `Graphs/` (`pair<int,int>` = neighbour and weight).

</details>

---

# 3. Quick Comparison

| Container | Data structure
|---|---|
| `vector` | Dynamic array |
| `list` | Doubly linked list |
| `forward_list` | Singly linked list |
| `stack` | Stack | top only |
| `queue` | Queue | front / back only |
| `priority_queue` | Heap | top only |
| `unordered_map` | Hash table |

---

# 4. Common Operations Side by Side

| Task | `vector` | `list` | `forward_list` | `stack` | `queue` | `priority_queue` |
|---|---|---|---|---|---|---|
| Add | `push_back` | `push_back` / `push_front` | `push_front` | `push` | `push` | `push` |
| Remove | `pop_back` | `pop_back` / `pop_front` | `pop_front` | `pop` | `pop` | `pop` |
| Read | `front` / `back` / `[]` | `front` / `back` | `front` | `top` | `front` / `back` | `top` |
| Size | `size` | `size` | not available | `size` | `size` | `size` |
| Empty check | `empty` | `empty` | `empty` | `empty` | `empty` | `empty` |
| Iterators | yes | yes | yes | no | no | no |

---

# 5. Important Concepts

- **Header and namespace:** include the matching header (for example `<vector>`) and use `using namespace std;` or the `std::` prefix. `priority_queue` lives in `<queue>`.
- **Container adapters** (`stack`, `queue`, `priority_queue`) wrap another container and expose only a few operations, so there are no iterators and no random access.
- **`push` vs `emplace`:** `emplace` builds the element in place from constructor arguments, avoiding a temporary copy.
- **Iterator invalidation:** inserting into a `vector` can invalidate every iterator (reallocation); erasing invalidates the erased position and, for `vector`, everything after it. `list` and `forward_list` only invalidate the erased node.
- **Empty containers:** reading `front()`, `back()` or `top()` of an empty container is undefined behaviour. Check `empty()` first.
- **Complexities** above are the usual guaranteed or expected ones; `unordered_map` is `O(n)` in the worst case when many keys collide.
