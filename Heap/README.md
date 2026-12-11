<h1 align="center">Heap</h1>

A complete **Max Heap and Min Heap implementation in C++** using a raw dynamic array — covering insertion, extraction, arbitrary-key removal, searching, and the two core sift operations `heapifyUp()` and `heapifyDown()`.

## 📌 Overview

A Heap is a **complete binary tree** that satisfies the heap property. It is stored in a plain array (no node pointers), so the tree shape is implied by the indexes.

- **Max Heap** → every parent is `>=` its children, so the **largest** value is at the root (`arr[0]`).
- **Min Heap** → every parent is `<=` its children, so the **smallest** value is at the root (`arr[0]`).

```text
Max Heap (tree view)            Array representation

         50                     Index:  0    1    2    3    4    5
        /  \                    Array: [50 | 30 | 40 | 10 | 20 | 35]
      30    40
     /  \   /                  count    = 6   (elements stored)
   10   20 35                   capacity = 10  (allocated size)
```

### Parent / child index formulas (0-based)

| Relation | Formula |
|---|---|
| Parent of `i` | `(i - 1) / 2` |
| Left child of `i` | `2 * i + 1` |
| Right child of `i` | `2 * i + 2` |

```text
Index 1 (value 30):  parent = (1-1)/2 = 0   left = 3   right = 4
Index 2 (value 40):  parent = (2-1)/2 = 0   left = 5   right = 6 (does not exist, 6 >= count)
```

Both classes keep the same three private members:

```cpp
int* arr;
int count;
int capacity;
```

- `arr` → dynamically allocated array holding the heap
- `count` → number of elements currently stored
- `capacity` → total allocated space (fixed — the heap does **not** regrow)

---

# 1. Max Heap (`Max Heap.cpp`)

## 1.1 Private Helpers

<details>
<summary><b>heapifyUp(int i)</b> — Move an element up while it is larger than its parent</summary>

### Purpose

Used after insertion. Compares the node with its parent `(i - 1) / 2` and swaps while the node is larger. Stops at the root or when the parent is already `>=` the node.

### Code

```cpp
void heapifyUp(int i)
{
    while (i > 0)
    {
        int p = (i - 1) / 2;

        if (arr[i] > arr[p])
        {
            swap(arr[i], arr[p]);
            i = p;
        }
        else
        {
            break;
        }
    }
}
```

```text
insert 45 into [50, 30, 40, 10, 20, 35]

[50, 30, 40, 10, 20, 35, 45]     45 at index 6, parent index 2 (40)
45 > 40  →  swap
[50, 30, 45, 10, 20, 35, 40]     45 at index 2, parent index 0 (50)
45 < 50  →  stop
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>heapifyDown(int i)</b> — Move an element down until both children are smaller</summary>

### Purpose

Used after extraction/removal. Picks the largest among the node and its (existing) children. If a child is larger, swaps with it and continues from the child's position; otherwise stops.

### Code

```cpp
void heapifyDown(int i)
{
    while (true)
    {
        int largest = i;
        int left = (i * 2) + 1;
        int right = (i * 2) + 2;

        if (left < count && arr[left]>arr[largest])
        {
            largest = left;
        }

        if (right < count && arr[right]>arr[largest])
        {
            largest = right;
        }

        if (largest == i)
        {
            break;
        }

        swap(arr[i], arr[largest]);
        i = largest;
    }
}
```

```text
extractMax on [50, 30, 40, 10, 20, 35]

move last (35) to root:  [35, 30, 40, 10, 20]
children of 0: 30, 40  →  largest = 40  →  swap
[40, 30, 35, 10, 20]     35 at index 2, children (5, 6) do not exist → stop
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
## 1.2 Public Functions

<details>
<summary><b>MaxHeap(int c)</b> — Constructor</summary>

### Purpose

Allocates an array of `c` integers and starts with an empty heap (`count = 0`).

### Code

```cpp
MaxHeap(int c)
{
    capacity = c;
    arr = new int[capacity];
    count = 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(c)`

</details>

---
<details>
<summary><b>~MaxHeap()</b> — Destructor</summary>

### Purpose

Frees the dynamically allocated array.

### Code

```cpp
~MaxHeap()
{
    delete[] arr;
    arr = nullptr;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>empty()</b> — Check whether the heap is empty</summary>

### Purpose

Returns `true` when no elements are stored.

### Code

```cpp
bool empty()
{
    return count == 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>insert(int value)</b> — Insert a new element</summary>

### Purpose

Places the value at the first free slot (the end of the array), increases `count`, then restores the heap property with `heapifyUp()`. There is no capacity check, so inserting more than `capacity` elements overflows the array.

### Code

```cpp
void insert(int value)
{
    arr[count] = value;
    int index = count;
    count++;

    heapifyUp(index);
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>getMax()</b> — Peek at the maximum element</summary>

### Purpose

Returns the root (`arr[0]`) without removing it, or `-1` if the heap is empty.

### Code

```cpp
int getMax()
{
    if (empty())
    {
        return -1;
    }

    return arr[0];
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>extractMax()</b> — Remove and return the maximum element</summary>

### Purpose

Saves the root, moves the last element to the root, decrements `count`, then sifts the new root down with `heapifyDown(0)`. It does not check for an empty heap, so call `empty()` first.

### Code

```cpp
int extractMax()
{
    int max = arr[0];
    arr[0] = arr[count - 1];
    count--;

    if (count > 0)
    {
        heapifyDown(0);
    }

    return max;
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>search(int key)</b> — Linear search for a key</summary>

### Purpose

A heap is not ordered for searching, so every element may need to be checked. Returns `true` if the key exists.

### Code

```cpp
bool search(int key)
{
    for (int i = 0;i < count; i++)
    {
        if (arr[i] == key)
        {
            return true;
        }
    }

    return false;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>remove(int key)</b> — Remove a specific key</summary>

### Purpose

Finds the key with a linear scan, overwrites it with the last element, decrements `count`, then fixes the heap: if the moved element is larger than its parent it goes up with `heapifyUp()`, otherwise it goes down with `heapifyDown()`. Returns `false` if the key is not found.

### Code

```cpp
bool remove(int key)
{
    int index = -1;
    for (int i = 0;i < count; i++)
    {
        if (arr[i] == key)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        return false;
    }

    arr[index] = arr[count - 1];
    count--;

    if (index < count)
    {
        int p = (index - 1) / 2;
        if (index > 0 && arr[index] > arr[p])
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(index);
        }
    }

    return true;

}
```

The scan costs `O(n)`; the repair afterwards costs only `O(log n)`.

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>display()</b> — Print the heap array</summary>

### Purpose

Prints the underlying array in index order (not sorted order).

### Code

```cpp
void display()
{
    cout << "Array is: ";
    for (int i = 0;i < count;i++)
    {
        cout << arr[i];
        if (i != count - 1)
        {
            cout << ",";
        }
    }
    cout << endl;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---
---

# 2. Min Heap (`Min Heap.cpp`)

The Min Heap is the mirror image of the Max Heap: every comparison is reversed, so the smallest value sits at the root.

## 2.1 Private Helpers

<details>
<summary><b>heapifyUp(int i)</b> — Move an element up while it is smaller than its parent</summary>

### Purpose

Used after insertion. Swaps the node with its parent `(i - 1) / 2` while the parent is larger. Stops at the root or when the parent is already `<=` the node.

### Code

```cpp
void heapifyUp(int i)
{
    while (i > 0)
    {
        int p = (i - 1) / 2;

        if (arr[p] > arr[i])
        {
            swap(arr[p], arr[i]);
            i = p;
        }
        else
        {
            break;
        }
    }
}
```

```text
insert 5 into [10, 20, 15, 30, 25]

[10, 20, 15, 30, 25, 5]     5 at index 5, parent index 2 (15)  →  swap
[10, 20, 5, 30, 25, 15]     5 at index 2, parent index 0 (10)  →  swap
[5, 20, 10, 30, 25, 15]     root reached → stop
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>heapifyDown(int i)</b> — Move an element down until both children are larger</summary>

### Purpose

Finds the smallest among the node and its existing children. If a child is smaller, swaps with it and continues from there; otherwise stops. (The `.cpp` file also contains a Roman-Urdu comment block above this function explaining the same steps.)

### Code

```cpp
void heapifyDown(int i)
{
    while (true)
    {
        int smallest = i;

        int left = (2 * i) + 1;
        int right = (2 * i) + 2;

        // left < count check krta ha k left child exist krta ha k nhi
        // or kia us left ki value current smallest se choti ha
        if (left < count && arr[left] < arr[smallest])
        {
            smallest = left;
        }

        if (right < count && arr[right] < arr[smallest])
        {
            smallest = right;
        }

        if (smallest == i)
        {
            break;
        }

        swap(arr[i], arr[smallest]);

        // Swap ke baad index ko child ki position par le jao
        // taake us node ko uske naye children ke saath check kar sakein
        i = smallest;
    }
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
## 2.2 Public Functions

<details>
<summary><b>MinHeap(int c)</b> — Constructor</summary>

### Purpose

Allocates an array of `c` integers and starts with an empty heap.

### Code

```cpp
MinHeap(int c)
{
    capacity = c;
    arr = new int[capacity];
    count = 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(c)`

</details>

---
<details>
<summary><b>~MinHeap()</b> — Destructor</summary>

### Purpose

Frees the dynamically allocated array.

### Code

```cpp
~MinHeap()
{
    delete[] arr;
    arr = nullptr;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>empty()</b> — Check whether the heap is empty</summary>

### Purpose

Returns `true` when no elements are stored.

### Code

```cpp
bool empty()
{
    return count == 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>insert(int data)</b> — Insert a new element</summary>

### Purpose

Places the value at the end of the array, increases `count`, then restores the heap property with `heapifyUp()`. There is no capacity check.

### Code

```cpp
void insert(int data)
{
    arr[count] = data;
    int index = count;
    count++;

    heapifyUp(index);
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>getMin()</b> — Peek at the minimum element</summary>

### Purpose

Intended to return the root (`arr[0]`) without removing it. **Note:** the condition is written as `if (!empty())`, which is inverted — on a non-empty heap it prints `Heap is Empty` and returns `-1`, and on an empty heap it reads `arr[0]`. It should be `if (empty())`.

### Code

```cpp
int getMin()
{
    if (!empty())
    {
        cout << "Heap is Empty" << endl;
        return -1;
    }

    return arr[0];
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>search(int key)</b> — Linear search for a key</summary>

### Purpose

Scans the array and returns `true` if the key exists.

### Code

```cpp
bool search(int key)
{
    for (int i = 0;i < count; i++)
    {
        if (arr[i] == key)
        {
            return true;
        }
    }

    return false;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>remove(int key)</b> — Remove a specific key</summary>

### Purpose

Finds the key, overwrites it with the last element, decrements `count`, then fixes the heap: if the moved element is smaller than its parent it goes up with `heapifyUp()`, otherwise it goes down with `heapifyDown()`. Returns `false` if the key is not found.

### Code

```cpp
bool remove(int key) // remove a specific element
{
    int index = -1;
    for (int i = 0;i < count;i++)
    {
        if (arr[i] == key)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        return false;
    }

    /*
    Jis index par value mili thi, wahan heap ka last element rakh dete hain.
    heapSize-- kar dete hain, taake last element heap se logically remove ho jaye.
    Check karte hain ke replacement element parent se chhota hai ya nahi :
        - Parent se chhota hai : heapifyUp(index) — element ko upar le jana hai.
        - Parent se chhota nahi : heapifyDown(index) — element ko neeche le jana hai.
    */

    arr[index] = arr[count - 1];
    count--;

    if (index < count)
    {
        int p = (index - 1) / 2;

        if (index > 0 && arr[index] < arr[p])
        {
            heapifyUp(index);
        }
        else
        {
            heapifyDown(index);
        }
    }

    return true;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>extractMin()</b> — Remove and return the minimum element</summary>

### Purpose

Saves the root, moves the last element to the root, decrements `count`, then calls `heapifyDown(0)`. It does not check for an empty heap, so call `empty()` first.

### Code

```cpp
int extractMin()  // remove min element
{
    int minValue = arr[0];
    arr[0] = arr[count - 1]; // last wali value ko top pr laate hain

    count--;


    // agar size 0 nahi hai to uper wale ko neeche bhejna hota ha is liye 0 bheja uper
    if (count > 0)
    {
        heapifyDown(0);
    }

    return minValue;
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>display()</b> — Print the heap array</summary>

### Purpose

Prints the underlying array in index order (not sorted order).

### Code

```cpp
void display()
{
    cout << "Array is: ";
    for (int i = 0;i < count;i++)
    {
        cout << arr[i];
        if (i != count - 1)
        {
            cout << ",";
        }
    }
    cout << endl;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 3. Max Heap vs Min Heap

| Feature | Max Heap | Min Heap |
|---|---|---|
| Root holds | Largest value | Smallest value |
| Heap property | `parent >= children` | `parent <= children` |
| Peek | `getMax()` | `getMin()` |
| Extract | `extractMax()` | `extractMin()` |
| Sift up when | `arr[i] > arr[parent]` | `arr[parent] > arr[i]` |
| Sift down picks | `largest` child | `smallest` child |
| Typical use | Priority queue (highest first), heap sort ascending | Priority queue (lowest first), Dijkstra, k-largest elements |

---

# 4. Complete Function Checklist

| # | Function | Category | Max Heap | Min Heap |
|---|---|---|:---:|:---:|
| 1 | `heapifyUp()` | Helper | ✅ | ✅ |
| 2 | `heapifyDown()` | Helper | ✅ | ✅ |
| 3 | Constructor | Basic | ✅ | ✅ |
| 4 | Destructor | Basic | ✅ | ✅ |
| 5 | `empty()` | Basic | ✅ | ✅ |
| 6 | `insert()` | Insertion | ✅ | ✅ |
| 7 | `getMax()` / `getMin()` | Peek | ✅ | ✅ |
| 8 | `extractMax()` / `extractMin()` | Deletion | ✅ | ✅ |
| 9 | `remove()` | Deletion | ✅ | ✅ |
| 10 | `search()` | Searching | ✅ | ✅ |
| 11 | `display()` | Traversal | ✅ | ✅ |

---

# 5. Complexity Cheat Sheet

| Operation | Time Complexity |
|---|---|
| Insert | `O(log n)` |
| Get Max / Get Min | `O(1)` |
| Extract Max / Extract Min | `O(log n)` |
| Search | `O(n)` |
| Remove (by key) | `O(n)` |
| heapifyUp / heapifyDown | `O(log n)` |
| Display | `O(n)` |
| Empty check | `O(1)` |

---

# 6. Important Concepts

- A heap is a **complete** binary tree, so it fits in an array with no gaps.
- Parent = `(i - 1) / 2`, left = `2i + 1`, right = `2i + 2`.
- The height of a heap with `n` elements is `O(log n)`, which is why sifting is logarithmic.
- A heap is **not sorted** — only the root is guaranteed to be the max (or min). That is why `search()` is `O(n)`.
- `insert()` adds at the end and sifts **up**; `extract` moves the last element to the root and sifts **down**.
- In `remove(key)` the replacement element may need to go **either** way, so the code compares it with its parent first.
- Capacity is fixed: neither class resizes, so the caller must not exceed `capacity`.
- `extractMax()` / `extractMin()` assume the heap is not empty.

---

# 7. Algorithm Categories

### Basic Heap
- Constructor / Destructor
- `empty()`
- `heapifyUp()`
- `heapifyDown()`

### Modification
- `insert()`
- `extractMax()` / `extractMin()`
- `remove()`

### Access and Searching
- `getMax()` / `getMin()`
- `search()`

### Utility
- `display()`
