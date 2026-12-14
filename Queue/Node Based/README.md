<h1 align="center">Node Based Queue</h1>

A complete **Node Based (Linked List) Queue implementation in C++** with enqueue, dequeue, front/rear access, size, display and search. It uses a singly linked list (each node points to the next node) with `front` and `rear` pointers.

## 📌 Overview

A queue is a line of items. It follows the **FIFO** rule (First In, First Out). The first item that enters is the first item that leaves. You add items at the **rear** (the back). You remove items from the **front**.

This code keeps each item in a node. A pointer is a variable that holds the memory address of another object. The queue keeps two pointers, one for each end. So it can reach both ends in `O(1)` time. It also has no fixed capacity.

```text
frontNode                          rearNode
    ↓                                  ↓
[10 | •] → [20 | •] → [30 | •] → NULL

dequeue ← removes from the front
enqueue → adds after the rear
```

---

# 1. Node Structure

```cpp
class Node {
public:
    int data;
    Node* next;

    Node(int d)
    {
        data = d;
        next = nullptr;
    }
};
```

- `data` → the value saved in the node
- `next` → pointer to the next node (`nullptr` for the last node)

The queue has three private members:

```cpp
Node* frontNode;
Node* rearNode;
int count;
```

- `frontNode` → the first node (the next one to remove), `nullptr` when the queue is empty
- `rearNode` → the last node (the newest one), `nullptr` when the queue is empty
- `count` → how many nodes are in the queue now

---

# 2. Constructor and Destructor

<details>
<summary><b>Queue()</b> — Make an empty queue</summary>

### Purpose

Both pointers start as `nullptr`. `count` starts as `0`.

### Code

```cpp
Queue()
{
    frontNode = nullptr;
    rearNode = nullptr;
    count = 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>~Queue()</b> — Delete every node</summary>

### Purpose

This calls `dequeue()` again and again until the queue is empty. So every node is deleted. No memory is lost (no memory leak).

### Code

```cpp
~Queue()
{
    while (!empty())
    {
        dequeue();
    }
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 3. Insertion and Deletion

<details>
<summary><b>enqueue(int data)</b> — Add an item at the rear</summary>

### Purpose

This creates a new node. If the queue is empty, the new node becomes both `frontNode` and `rearNode`. If not, the new node is linked after the current rear (`rearNode->next`). Then it becomes the new `rearNode`. There is no overflow check, because memory is created for each node.

### Code

```cpp
// Rear par add karna
void enqueue(int data)
{
    Node* newNode = new Node(data);

    if (empty())
    {
        frontNode = newNode;
        rearNode = newNode;
    }
    else
    {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    count++;
}
```

```text
Before:  front → [10] → [20] → NULL
                         ↑
                        rear

enqueue(30)

After:   front → [10] → [20] → [30] → NULL
                                ↑
                               rear
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>dequeue()</b> — Remove the item at the front</summary>

### Purpose

If the queue is empty, it prints `Queue Underflow!` and stops. If not, it saves the front node in `temp`. Then it moves `frontNode` to the next node. It deletes the old node and lowers `count` by one. If that was the last node, it also sets `rearNode` to `nullptr`. This stops `rearNode` from pointing to deleted memory (a dangling pointer).

### Code

```cpp
// Front se element nikalna
void dequeue()
{
    if (empty())
    {
        cout << "Queue Underflow!" << endl;
        return;
    }

    Node* temp = frontNode;
    frontNode = frontNode->next;
    delete temp;
    count--;

    // agar queue khali ho gayi to rear bhi null kar do
    if (frontNode == nullptr)
    {
        rearNode = nullptr;
    }
}
```

```text
Before:  front → [10] → [20] → [30] → NULL
                  ↑                    
                 temp

After:   front → [20] → [30] → NULL      ([10] deleted)
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 4. Access

<details>
<summary><b>front()</b> — Read the first item</summary>

### Purpose

This gives the data of `frontNode`. It does not remove the node. If the queue is empty, it prints `Queue is empty!` and returns `-1`.

### Code

```cpp
int front()
{
    if (empty())
    {
        cout << "Queue is empty!" << endl;
        return -1;
    }
    return frontNode->data;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>rear()</b> — Read the last item</summary>

### Purpose

This gives the data of `rearNode`. It does not remove the node. If the queue is empty, it prints `Queue is empty!` and returns `-1`.

### Code

```cpp
int rear()
{
    if (empty())
    {
        cout << "Queue is empty!" << endl;
        return -1;
    }
    return rearNode->data;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 5. Status

<details>
<summary><b>empty()</b> — Check if the queue has no items</summary>

### Purpose

The queue is empty when `count` is `0`.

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
<summary><b>size()</b> — Number of items</summary>

### Purpose

This returns `count`. So we know the size without walking through the list.

### Code

```cpp
int size()
{
    return count;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 6. Traversal and Searching

<details>
<summary><b>display()</b> — Print the items from front to rear</summary>

### Purpose

This starts at `frontNode`. It follows the `next` pointers until it reaches `nullptr`. It prints each value on the way.

### Code

```cpp
void display()
{
    Node* curr = frontNode;
    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}
```

```text
front → [10] → [20] → [30] → NULL
Output: 10 20 30
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>search(int key)</b> — Check if a value exists</summary>

### Purpose

This is a linear search (it checks one node after another) from the front node. It returns `true` at the first match. If there is no match, it returns `false`.

### Code

```cpp
bool search(int key)
{
    Node* curr = frontNode;
    while (curr != nullptr)
    {
        if (curr->data == key)
        {
            return true;
        }
        curr = curr->next;
    }
    return false;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 7. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `Node()` | Node |
| 2 | `Queue()` | Constructor |
| 3 | `~Queue()` | Destructor |
| 4 | `enqueue()` | Insertion |
| 5 | `dequeue()` | Deletion |
| 6 | `front()` | Access |
| 7 | `rear()` | Access |
| 8 | `empty()` | Status |
| 9 | `size()` | Status |
| 10 | `display()` | Traversal |
| 11 | `search()` | Searching |

---

# 8. Complexity Cheat Sheet

| Operation | Time |
|---|---:|
| Constructor | `O(1)` |
| Destructor | `O(n)` |
| `enqueue()` | `O(1)` |
| `dequeue()` | `O(1)` |
| `front()` | `O(1)` |
| `rear()` | `O(1)` |
| `empty()` | `O(1)` |
| `size()` | `O(1)` |
| `display()` | `O(n)` |
| `search()` | `O(n)` |

Space complexity of the whole queue: `O(n)`.

---

# 9. Important Concepts

- A queue is **FIFO**: add at the rear, remove from the front.
- A separate `rearNode` pointer makes `enqueue()` `O(1)`. Without it, we would need `O(n)` time to reach the last node.
- We add at the tail and remove at the head. So we never need to walk through the list for either one.
- When we remove the last node, **both** `frontNode` and `rearNode` must become `nullptr`. If not, `rearNode` will point to deleted memory.
- Unlike the array-based queue, this queue has no fixed capacity. So there is no overflow. The only limit is when the heap (the memory area) runs out of space.
- `front()` and `rear()` return `-1` on an empty queue. This can be confusing if `-1` is also a real value in the queue.
- `count` makes `empty()` and `size()` take `O(1)` time.
- The destructor deletes every node. To copy the class safely, you need a copy constructor and a copy assignment operator (the Rule of Three).

---

# 10. Operation Categories

### Structure
- Node

### Construction & Memory
- Constructor
- Destructor

### Modification
- `enqueue()`
- `dequeue()`

### Access
- `front()`
- `rear()`

### Status
- `empty()`
- `size()`

### Traversal & Searching
- `display()`
- `search()`
