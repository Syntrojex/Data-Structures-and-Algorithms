<h1 align="center">Array Based Queue</h1>

A complete **Array Based (Circular) Queue implementation in C++** with enqueue, dequeue, front/rear access, empty/full checks, display and search. It uses a dynamic array with a fixed size.

## 📌 Overview

A queue is a line of items. It follows the **FIFO** rule (First In, First Out). The first item that enters is the first item that leaves. You add items at the **rear** (the back). You remove items from the **front**.

This code keeps the items in an array with a fixed size. It treats the array as **circular** (like a circle). When `front` or `rear` reaches the end of the array, it goes back to index `0`. It does this with the modulo operator (`%`). This way, the empty slots at the start of the array can be used again.

```text
capacity = 5

index :   0     1     2     3     4
        ┌─────┬─────┬─────┬─────┬─────┐
        │ 10  │ 20  │ 30  │     │     │
        └─────┴─────┴─────┴─────┴─────┘
           ↑           ↑
         front        rear

enqueue → rear = (rear + 1) % capacity
dequeue → front = (front + 1) % capacity
```

---

# 1. Class Members

```cpp
int* arr;
int rear;
int front;
int capacity;
int count;
```

- `arr` → the array (made at run time) that holds the items
- `rear` → index of the last item added (starts at `-1`)
- `front` → index of the first item (starts at `0`)
- `capacity` → the most items the queue can hold
- `count` → how many items are in the queue now

`count` tells us if the queue is **empty** or **full**. In a circular array, `front` and `rear` alone cannot show the difference.

---

# 2. Constructor and Destructor

<details>
<summary><b>Queue(int c)</b> — Make the array and set the starting indices</summary>

### Purpose

This saves the capacity. It creates the array on the heap (the memory area for dynamic data). It starts with an empty queue (`front = 0`, `rear = -1`, `count = 0`). After the first `enqueue`, `rear` becomes `0`.

### Code

```cpp
Queue(int c)
{
    capacity = c;
    arr = new int[capacity];
    front = 0;
    rear = -1;
    count = 0;
}
```

### Complexity

- Time: `O(1)` (excluding allocation of the array)
- Space: `O(capacity)`

</details>

---

<details>
<summary><b>~Queue()</b> — Free the array memory</summary>

### Purpose

This frees the array memory on the heap. Then it sets the pointer to `nullptr`. A pointer is a variable that holds a memory address. Setting it to `nullptr` stops it from pointing to memory that is already freed (a dangling pointer).

### Code

```cpp
~Queue()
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

# 3. Status Checks

<details>
<summary><b>isFull()</b> — Check if the queue has no free slot</summary>

### Purpose

The queue is full when the number of items equals the capacity.

### Code

```cpp
bool isFull()
{
    return count == capacity;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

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

# 4. Insertion and Deletion

<details>
<summary><b>enqueue(int data)</b> — Add an item at the rear</summary>

### Purpose

If the queue is full, it prints `Queue Overflow!` and stops. If not, `rear` moves one step forward (it goes back to the start with `%` when needed). The value is saved at that place. Then `count` goes up by one.

### Code

```cpp
// Rear pr add krna 
void enqueue(int data)
{
    if (isFull())
    {
        cout << "Queue Overflow!" << endl;
        return;
    }

    rear = (rear + 1) % capacity;
    arr[rear] = data;
    count++;
}
```

```text
capacity = 4, rear at last index

[ _ | 20 | 30 | 40 ]      front = 1, rear = 3
                    enqueue(50)
rear = (3 + 1) % 4 = 0

[ 50 | 20 | 30 | 40 ]      front = 1, rear = 0  (full)
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>dequeue()</b> — Remove the item at the front</summary>

### Purpose

If the queue is empty, it prints `Queue Underflow!` and stops. If not, `front` moves one step forward (it goes back to the start with `%` when needed). Then `count` goes down by one. The old value is not erased. The slot is just marked as free. A later `enqueue` will write a new value over it.

### Code

```cpp
// Front se Element nikalna 
void dequeue()
{
    if (empty())
    {
        cout << "Queue Underflow!" << endl;
        return;
    }
    front = (front + 1) % capacity;
    count--;
}
```

```text
[ 10 | 20 | 30 | _ ]      front = 0, rear = 2
            dequeue()
front = (0 + 1) % 4 = 1

[ 10 | 20 | 30 | _ ]      front = 1, rear = 2   (10 is now ignored)
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 5. Access

<details>
<summary><b>front()</b> — Read the first item</summary>

### Purpose

This gives the item at index `front`. It does not remove the item.

### Code

```cpp
int front()
{
    return arr[front];
}
```

### Note

This function does not check if the queue is empty. If you call it on an empty queue, it gives old or random data. Always check `empty()` first.

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>rear()</b> — Read the last item</summary>

### Purpose

This gives the item at index `rear`. It does not remove the item.

### Code

```cpp
int rear()
{
    return arr[rear];
}
```

### Note

Like `front()`, it does not check if the queue is empty. In a new queue, `rear` is `-1`. So do not call it before the first `enqueue`.

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 6. Traversal and Searching

<details>
<summary><b>display()</b> — Print the items</summary>

### Purpose

This loops `count` times. It prints the array items with a space between them.

### Code

```cpp
void display()
{
    for (int i = 0;i < count;i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}
```

### Note

The loop starts at index `0`, not at `front`. So the output shows the correct queue order only when `front == 0` (no wrap-around yet). After some dequeues, the index must be `(front + i) % capacity` to print correctly.

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>search(int key)</b> — Check if a value exists</summary>

### Purpose

This is a linear search (it checks one slot after another) over the first `count` array slots. It returns `true` at the first match. If there is no match, it returns `false`.

### Code

```cpp
bool search(int key)
{
    for (int i = 0;i < count;i++)
    {
        if (arr[i] == key)
        {
            return true;
        }
    }

    return false;
}
```

### Note

Like `display()`, it starts from index `0`. So it is fully correct only when `front == 0`.

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 7. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `Queue(int c)` | Constructor |
| 2 | `~Queue()` | Destructor |
| 3 | `isFull()` | Status Check |
| 4 | `empty()` | Status Check |
| 5 | `enqueue()` | Insertion |
| 6 | `dequeue()` | Deletion |
| 7 | `front()` | Access |
| 8 | `rear()` | Access |
| 9 | `display()` | Traversal |
| 10 | `search()` | Searching |

---

# 8. Complexity Cheat Sheet

| Operation | Time |
|---|---:|
| Constructor | `O(1)` |
| Destructor | `O(1)` |
| `isFull()` | `O(1)` |
| `empty()` | `O(1)` |
| `enqueue()` | `O(1)` |
| `dequeue()` | `O(1)` |
| `front()` | `O(1)` |
| `rear()` | `O(1)` |
| `display()` | `O(n)` |
| `search()` | `O(n)` |

Space complexity of the whole queue: `O(capacity)`.

---

# 9. Important Concepts

- A queue is **FIFO**: add at the rear, remove from the front.
- The array is used as a **circle**. `(index + 1) % capacity` sends an index back to `0` after the last slot.
- `count` shows if the queue is empty or full. Without it, `front` and `rear` look the same in both cases.
- `rear` starts at `-1`. So the first `enqueue` (`(-1 + 1) % capacity`) goes to index `0`.
- `dequeue()` does not erase data. It only moves `front` and lowers `count`.
- The capacity is fixed when the queue is created. A full queue refuses new items and prints `Queue Overflow!`.
- The class manages raw memory (`new[]` / `delete[]`). To copy it safely, you need a copy constructor and a copy assignment operator (the Rule of Three).
- In this file, the data members `front` and `rear` have the same names as the functions `front()` and `rear()`. C++ does not allow a data member and a function with the same name in one class. You must rename them (for example `frontIndex`, `rearIndex`) before the file compiles.

---

# 10. Operation Categories

### Construction & Memory
- Constructor
- Destructor

### Status Checks
- `isFull()`
- `empty()`

### Modification
- `enqueue()`
- `dequeue()`

### Access
- `front()`
- `rear()`

### Traversal & Searching
- `display()`
- `search()`
