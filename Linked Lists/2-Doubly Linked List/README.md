<h1 align="center">Doubly Linked List</h1>

A full **Doubly Linked List in C++**. It has `head` and `tail` pointers, forward and backward display, a custom iterator, function-pointer traversal, and useful linked-list algorithms.

## 📌 Overview

A Doubly Linked List is a data structure made of nodes in a line. Each node stores a value. It also has a pointer to the next node and a pointer to the previous node. (A pointer holds the address of another node.)

```text
Head                                  Tail
 ↓                                     ↓
NULL ← [• | 10 | •] ⇄ [• | 20 | •] ⇄ [• | 30 | •] → NULL
        prev  data next
```

Every node knows the node before it. So you can move through the list in both directions. The list also keeps a `tail` pointer, so working at the end of the list is fast.

---

# 1. Node Structure

```cpp
class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int data)
    {
        this->data = data;
        next = NULL;
        prev = NULL;
    }

    ~Node() {}
};
```

- `data` → the value saved in the node
- `next` → pointer to the next node (`NULL` for the last node)
- `prev` → pointer to the previous node (`NULL` for the first node)

The list itself has three private variables:

```cpp
Node* head;
Node* tail;
int size;
```

- `head` → pointer to the first node (`NULL` when the list is empty)
- `tail` → pointer to the last node (`NULL` when the list is empty)
- `size` → how many nodes are in the list now

---

# 2. Custom Iterator

The `Iterator` class is a private class inside the list class. It lets you loop over the list like an STL container (such as `vector`). It only moves forward, using `next`.

<details>
<summary><b>Iterator Constructor</b></summary>

Saves the node where the loop starts.

```cpp
Iterator(Node* node)
{
    current = node;
}
```

</details>

---

<details>
<summary><b>operator*()</b> — Get the value of the current node</summary>

Returns a reference to the data of the current node.

```cpp
int& operator*()
{
    return current->data;
}
```

With this, you can write:

```cpp
cout << *it;
```

</details>

---

<details>
<summary><b>operator++()</b> — Move to the next node</summary>

Moves the iterator to the next node. If it is already at the end, it does nothing.

```cpp
Iterator& operator++()
{
    if (current != NULL)
    {
        current = current->next;
    }
    return *this;
}
```

```text
[10] ⇄ [20] ⇄ [30] → NULL
 ↑
it

++it

[10] ⇄ [20] ⇄ [30] → NULL
        ↑
        it
```

</details>

---

<details>
<summary><b>operator!=(), begin(), end()</b> — Compare, and mark the start and end</summary>
<br>

```cpp
bool operator!=(const Iterator& other)
{
    return current != other.current;
}
```

```cpp
Iterator begin()
{
    return Iterator(head);
}
```

```cpp
Iterator end()
{
    return Iterator(NULL);
}
```

Together, they let you write:

```cpp
for (auto it = l1.begin(); it != l1.end(); ++it)
    cout << *it;
```

</details>

---

# 3. Constructor and Destructor

<details>
<summary><b>Default Constructor</b></summary>
<br>

```cpp
DoublyLinkedList()
{
    head = NULL;
    tail = NULL;
    size = 0;
}
```

</details>

---

<details>
<summary><b>~DoublyLinkedList()</b> — Free every node</summary>

### Purpose

Starts at `head` and moves forward with `next`. Before it deletes the current node, it saves the next node. This way, no node is lost. At the end, it sets `head` and `tail` to `NULL`.

### Code

```cpp
~DoublyLinkedList()
{
    Node* current = head;

    while (current != NULL)
    {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    head = NULL;
    tail = NULL;
}
```

```text
[10] ⇄ [20] ⇄ [30]

delete 10
delete 20
delete 30
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 4. Basic Operations

<details>
<summary><b>isEmpty()</b> — Check if the list has no nodes</summary>
<br>

```cpp
bool isEmpty()
{
    return head == NULL;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>display()</b> — Print the list forward (head → tail)</summary>

### Purpose

Starts at `head` and follows the `next` pointers until it reaches `NULL`.

### Code

```cpp
void display()
{
    if (isEmpty())
    {
        cout << "LinkedList is Empty" << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL)
    {
        cout << temp->data << "<->";
        temp = temp->next;
    }

    cout << "NULL" << endl;
}
```

### Example

```text
10<->20<->30<->NULL
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>displayReverse()</b> — Print the list backward (tail → head)</summary>

### Purpose

Starts at `tail` and follows the `prev` pointers. This works only because the list is doubly linked.

### Code

```cpp
void displayReverse()
{
    if (isEmpty())
    {
        cout << "LinkedList is Empty" << endl;
        return;
    }

    Node* temp = tail;

    while (temp != NULL)
    {
        cout << temp->data << "<->";
        temp = temp->prev;
    }

    cout << "NULL" << endl;
}
```

### Example

```text
30<->20<->10<->NULL
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>traverse(void (*func)(int))</b> — Give every value to a function you choose</summary>

### Purpose

Calls the given function once for every value, from head to tail. It shows how function pointers work with linked-list traversal.

### Code

```cpp
void traverse(void (*func)(int))
{
    Node* temp = head;

    while (temp != NULL)
    {
        func(temp->data);
        temp = temp->next;
    }
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 5. Insertion

<details>
<summary><b>insertAtStart(int value)</b> — Add a node at the start</summary>

### Purpose

If the list is empty, the new node becomes both `head` and `tail`. If not, the new node is connected in front of `head` using both `next` and `prev`.

### Code

```cpp
void insertAtStart(int value)
{
    Node* newNode = new Node(value);

    if (isEmpty())
    {
        head = tail = newNode;
    }
    else
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    size++;
}
```

### Dry Run

```text
Before: 10 ⇄ 20
Insert 5
After:  5 ⇄ 10 ⇄ 20
```

### Complexity

- Time: `O(1)`
- Space: `O(1)` excluding the new node

</details>

---

<details>
<summary><b>insertAtEnd(int value)</b> — Add a node at the end using tail</summary>

### Purpose

Uses the `tail` pointer, so it does not need to walk through the list. (A singly linked list without a tail must walk to the end.)

### Code

```cpp
void insertAtEnd(int value)
{
    Node* newNode = new Node(value);

    if (isEmpty())
    {
        head = tail = newNode;
    }
    else
    {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }

    size++;
}
```

### Dry Run

```text
Before: 10 ⇄ 20
Insert 30
After:  10 ⇄ 20 ⇄ 30
```

### Complexity

- Time: `O(1)`
- Space: `O(1)` excluding the new node

</details>

---

<details>
<summary><b>insertAt(int position, int value)</b> — Add a node at a position (counting starts at 1)</summary>

### Purpose

Position `1` calls `insertAtStart()`. Position `size + 1` calls `insertAtEnd()`. For a position in the middle, the loop stops at the node that is now at that position. The new node is then connected **before** it using `prev` and `next`.

### Code

```cpp
void insertAt(int position, int value)
{
    if (position < 1 || position > size + 1)
    {
        cout << "Invalid Position! Position must be between 1 and "
            << size + 1 << endl;
        return;
    }

    if (position == 1)
    {
        insertAtStart(value);
        return;
    }

    if (position == size + 1)
    {
        insertAtEnd(value);
        return;
    }

    Node* current = head;

    for (int i = 1; i < position; i++)
    {
        current = current->next;
    }

    Node* newNode = new Node(value);

    newNode->prev = current->prev;
    newNode->next = current;

    current->prev->next = newNode;
    current->prev = newNode;

    size++;
}
```

### Example

```text
Before:
10 ⇄ 20 ⇄ 30

insertAt(2, 15)       (current = node 20)

        ┌──────────────┐
10 ⇄ [15] ⇄ 20 ⇄ 30
        └──────────────┘

After:
10 ⇄ 15 ⇄ 20 ⇄ 30
```

### Complexity

- Time: `O(n)` (walks from `head` using `next`); `O(1)` for positions `1` and `size + 1`
- Space: `O(1)` excluding the new node

</details>

---

# 6. Deletion

<details>
<summary><b>deleteFromStart()</b> — Delete the first node</summary>

### Purpose

If `head == tail`, the list has only one node. Then both pointers become `NULL`. If not, `head` moves to the next node and its `prev` is set to `NULL`. After that, the old head is deleted.

### Code

```cpp
void deleteFromStart()
{
    if (isEmpty())
    {
        cout << "LinkedList is Empty" << endl;
        return;
    }

    if (head == tail)
    {
        delete head;
        head = tail = NULL;
    }
    else
    {
        Node* temp = head;

        head = head->next;
        head->prev = NULL;

        delete temp;
    }

    size--;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>deleteFromEnd()</b> — Delete the last node using tail and prev</summary>

### Purpose

Uses `tail->prev` to find the new last node right away, so it does not need to walk through the list.

### Code

```cpp
void deleteFromEnd()
{
    if (isEmpty())
    {
        cout << "LinkedList is Empty" << endl;
        return;
    }

    if (head == tail)
    {
        delete tail;
        head = tail = NULL;
    }
    else
    {
        Node* temp = tail;

        tail = tail->prev;
        tail->next = NULL;

        delete temp;
    }

    size--;
}
```

```text
Before: 10 ⇄ 20 ⇄ 30
                 ↑    ↑
              new    old
              tail   tail

After:  10 ⇄ 20 → NULL
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>deleteAt(int position)</b> — Delete a node at a position (counting starts at 1)</summary>

### Purpose

Position `1` calls `deleteFromStart()`. Position `size` calls `deleteFromEnd()`. For a node in the middle, the code first connects its two neighbours to each other. Then it deletes the node.

### Code

```cpp
void deleteAt(int position)
{
    if (position < 1 || position > size)
    {
        cout << "Out of Bounds" << endl;
        return;
    }

    if (position == 1)
    {
        deleteFromStart();
        return;
    }

    if (position == size)
    {
        deleteFromEnd();
        return;
    }

    Node* current = head;

    for (int i = 1; i < position; i++)
    {
        current = current->next;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;

    delete current;
    size--;
}
```

### Example

```text
Before:
10 ⇄ 20 ⇄ 30 ⇄ 40

deleteAt(3)           (current = node 30)

20.next = 40
40.prev = 20

After:
10 ⇄ 20 ⇄ 40
```

### Complexity

- Time: `O(n)` (walks from `head`); `O(1)` for the first and last positions
- Space: `O(1)`

</details>

---

<details>
<summary><b>emptyAfter(int position)</b> — Delete every node after a position</summary>

### Purpose

Cuts the list after the given position. That node becomes the new `tail`. Then the code deletes the cut-off nodes one by one and lowers `size` each time. If `position == size`, there is nothing to delete.

### Code

```cpp
void emptyAfter(int position)
{
    if (position < 1 || position > size)
    {
        cout << "Out of Bounds" << endl;
        return;
    }

    if (position == size)
    {
        return;
    }

    Node* current = head;

    for (int i = 1; i < position; i++)
    {
        current = current->next;
    }

    Node* deleteNode = current->next;

    current->next = NULL;
    tail = current;

    while (deleteNode != NULL)
    {
        Node* nextNode = deleteNode->next;
        delete deleteNode;
        deleteNode = nextNode;
        size--;
    }
}
```

### Example

```text
Before:
10 ⇄ 20 ⇄ 30 ⇄ 40 ⇄ 50

emptyAfter(3)

After:
10 ⇄ 20 ⇄ 30 → NULL
              ↑
             tail
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 7. Update

<details>
<summary><b>updateAtStart(int value)</b></summary>
<br>

```cpp
void updateAtStart(int value)
{
    if (isEmpty())
    {
        cout << "List is Empty" << endl;
        return;
    }

    head->data = value;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>updateAtEnd(int value)</b> — Uses tail directly</summary>
<br>

```cpp
void updateAtEnd(int value)
{
    if (isEmpty())
    {
        cout << "List is Empty" << endl;
        return;
    }

    tail->data = value;
}
```

### Complexity

- Time: `O(1)` (no traversal because of `tail`)
- Space: `O(1)`

</details>

---

<details>
<summary><b>updateAt(int position, int value)</b></summary>
<br>

```cpp
void updateAt(int position, int value)
{
    if (position < 1 || position > size)
    {
        cout << "Out of Bounds!" << endl;
        return;
    }

    Node* temp = head;

    for (int i = 1; i < position; i++)
    {
        temp = temp->next;
    }

    temp->data = value;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 8. Searching

<details>
<summary><b>search(int value)</b> — Print if a value is in the list</summary>
<br>

```cpp
void search(int value)
{
    if (isEmpty())
    {
        cout << "List is Empty. Element can't be found" << endl;
        return;
    }

    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->data == value)
        {
            cout << "Element Found in List" << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Element Not Found" << endl;
}
```

### Complexity

- Best: `O(1)`
- Worst: `O(n)`
- Space: `O(1)`

</details>

---

# 9. Reverse

<details>
<summary><b>reverse()</b> — Reverse the list by swapping next and prev in each node</summary>

### Purpose

In every node, `next` and `prev` are swapped. After that, `head` is the old last node. `tail` is the old first node (saved in `oldHead`).

### Code

```cpp
void reverse()
{
    if (isEmpty() || head == tail)
    {
        return;
    }

    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;

    Node* oldHead = head;

    while (current != NULL)
    {
        next = current->next;

        current->next = prev;
        current->prev = next;

        prev = current;
        current = next;
    }

    head = prev;
    tail = oldHead;
}
```

### Example

```text
Before:
head → 10 ⇄ 20 ⇄ 30 ← tail

After:
head → 30 ⇄ 20 ⇄ 10 ← tail
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 10. Rotation

<details>
<summary><b>rotate(int k)</b> — Rotate the list to the right</summary>

### Purpose

First, it joins `tail` and `head` to make a circle (using both `next` and `prev`). Then it finds the new tail. Last, it cuts the circle again and updates `head`, `tail`, `head->prev` and `tail->next`.

### Code

```cpp
void rotate(int k)
{
    if (isEmpty() || head == tail || k == 0)
    {
        return;
    }

    k = k % size;

    if (k == 0)
    {
        return;
    }

    // Make circular
    tail->next = head;
    head->prev = tail;

    int stepsToNewTail = size - k;

    Node* newTail = head;

    for (int i = 1; i < stepsToNewTail; i++)
    {
        newTail = newTail->next;
    }

    head = newTail->next;
    tail = newTail;

    head->prev = NULL;
    tail->next = NULL;
}
```

### Example

```text
Original:
1 ⇄ 2 ⇄ 3 ⇄ 4 ⇄ 5

rotate(2)

Result:
4 ⇄ 5 ⇄ 1 ⇄ 2 ⇄ 3
```

### Note

`k = k % size` avoids extra full rotations. The `tail` pointer closes the circle, so that step needs no walking. Only the walk to the new tail costs `O(n)`.

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 11. Find Middle

<details>
<summary><b>findMiddle()</b> — Slow and fast pointer method</summary>

### Purpose

`slow` moves one node at a time. `fast` moves two nodes at a time. When `fast` reaches the end, `slow` is at the middle. If the list has an even number of nodes, it returns the **second middle** node. If the list is empty, it returns `-1`.

### Code

```cpp
int findMiddle()
{
    if (isEmpty())
    {
        cout << "List is Empty" << endl;
        return -1;
    }

    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow->data;
}
```

```text
10 ⇄ 20 ⇄ 30 ⇄ 40
            ↑
        result (30)
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 12. Sorting

<details>
<summary><b>sort()</b> — Bubble Sort that can stop early</summary>

### Purpose

The code compares two neighbouring values. When needed, it swaps their **data** (the nodes and pointers do not move). The `swapped` flag lets the loop stop when a full pass makes no swaps.

### Code

```cpp
void sort()
{
    if (isEmpty() || size == 1)
    {
        cout << "Can't Be swapped" << endl;
        return;
    }

    bool swapped;

    do
    {
        swapped = false;

        Node* temp1 = head;
        Node* temp2 = temp1->next;

        while (temp2 != NULL)
        {
            if (temp1->data > temp2->data)
            {
                int data = temp1->data;
                temp1->data = temp2->data;
                temp2->data = data;

                swapped = true;
            }

            temp1 = temp1->next;
            temp2 = temp2->next;
        }

    } while (swapped);
}
```

### Example

```text
Before:
30 ⇄ 10 ⇄ 20 ⇄ 5

After:
5 ⇄ 10 ⇄ 20 ⇄ 30
```

### Complexity

- Best: `O(n)`
- Average/Worst: `O(n²)`
- Space: `O(1)`

</details>

---

# 13. Duplicate Removal

<details>
<summary><b>removeDuplicates()</b> — Remove duplicate values</summary>

### Purpose

`temp1` picks a value. `temp2` checks the rest of the list for copies of that value. The first copy stays. Each extra copy is removed from the list in both directions. The code updates `temp2->next`. Then, if there is a node after the duplicate, it fixes that node's `prev`. If the duplicate was the last node, it moves `tail` back to `temp2`.

### Code

```cpp
void removeDuplicates()
{
    Node* temp1 = head;

    while (temp1 != NULL)
    {
        Node* temp2 = temp1;

        while (temp2->next != NULL)
        {
            if (temp2->next->data == temp1->data)
            {
                Node* duplicate = temp2->next;

                temp2->next = duplicate->next;

                if (duplicate->next != NULL)
                {
                    duplicate->next->prev = temp2;
                }
                else
                {
                    tail = temp2;
                }

                delete duplicate;
                size--;
            }
            else
            {
                temp2 = temp2->next;
            }
        }

        temp1 = temp1->next;
    }
}
```

### Example

```text
Before:
10 ⇄ 20 ⇄ 10 ⇄ 30 ⇄ 20

After:
10 ⇄ 20 ⇄ 30
```

### Complexity

- Time: `O(n²)`
- Space: `O(1)`

</details>

---

# 14. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `Node()` / `~Node()` | Node |
| 2 | `Iterator` (ctor, `*`, `++`, `!=`) | Custom Iterator |
| 3 | `begin()` / `end()` | Custom Iterator |
| 4 | `DoublyLinkedList()` | Constructor |
| 5 | `~DoublyLinkedList()` | Destructor |
| 6 | `isEmpty()` | Basic Operation |
| 7 | `display()` | Basic Operation |
| 8 | `displayReverse()` | Basic Operation |
| 9 | `traverse()` | Function-Pointer Traversal |
| 10 | `insertAtStart()` | Insertion |
| 11 | `insertAtEnd()` | Insertion |
| 12 | `insertAt()` | Insertion |
| 13 | `deleteFromStart()` | Deletion |
| 14 | `deleteFromEnd()` | Deletion |
| 15 | `deleteAt()` | Deletion |
| 16 | `emptyAfter()` | Deletion |
| 17 | `updateAtStart()` | Update |
| 18 | `updateAtEnd()` | Update |
| 19 | `updateAt()` | Update |
| 20 | `search()` | Searching |
| 21 | `reverse()` | Reversal |
| 22 | `rotate()` | Rotation |
| 23 | `findMiddle()` | Find Middle |
| 24 | `sort()` | Sorting |
| 25 | `removeDuplicates()` | Duplicate Removal |

---

# 15. Complexity Cheat Sheet

| Operation | Time |
|---|---:|
| `isEmpty()` | `O(1)` |
| `display()` | `O(n)` |
| `displayReverse()` | `O(n)` |
| `traverse()` | `O(n)` |
| `insertAtStart()` | `O(1)` |
| `insertAtEnd()` | `O(1)` |
| `insertAt()` | `O(n)` |
| `deleteFromStart()` | `O(1)` |
| `deleteFromEnd()` | `O(1)` |
| `deleteAt()` | `O(n)` |
| `emptyAfter()` | `O(n)` |
| `updateAtStart()` | `O(1)` |
| `updateAtEnd()` | `O(1)` |
| `updateAt()` | `O(n)` |
| `search()` | `O(n)` |
| `reverse()` | `O(n)` |
| `rotate()` | `O(n)` |
| `findMiddle()` | `O(n)` |
| `sort()` | `O(n²)` |
| `removeDuplicates()` | `O(n²)` |
| Destructor | `O(n)` |

---

# 16. Important Concepts

- `head` points to the first node. `tail` points to the last node. Both are `NULL` when the list is empty.
- Every node has `next` **and** `prev`. The `prev` of the first node and the `next` of the last node are `NULL`.
- The `tail` pointer makes `insertAtEnd()`, `deleteFromEnd()` and `updateAtEnd()` fast: `O(1)`.
- The `prev` pointer lets `displayReverse()` and `deleteFromEnd()` work without scanning from the head.
- When `head == tail`, the list has exactly one node. Adding or deleting a node in this case needs special care for both pointers.
- Every insertion or deletion must fix **both** directions (`next` and `prev`). It must also keep `head`, `tail` and `size` correct.
- `insertAt()`, `deleteAt()` and `updateAt()` still start at `head` and walk forward, so they are `O(n)`.
- Positions in this class start at **1**, not 0.
- `reverse()` swaps `next` and `prev` in every node. Then `head` and `tail` change roles.
- `rotate()` first makes the list a circle. Then it cuts the circle again at the new tail.
- `findMiddle()` uses the common slow and fast pointer method.
- `sort()` is Bubble Sort. It uses a `swapped` flag to stop early. It swaps only the node data.
- The destructor frees every node. This class has no copy constructor and no copy assignment operator. So copying a list would copy only the raw pointers (Rule of Three).

---

# 17. Operation Categories

### Structure
- Node (`data`, `next`, `prev`)
- Custom Iterator

### Construction & Memory
- Default Constructor
- Destructor

### Basic Operations
- `isEmpty()`
- `display()`
- `displayReverse()`

### Modification
- Insertion
- Deletion
- Update

### Searching
- `search()`

### Rearrangement
- Reverse
- Rotation
- Find Middle

### Sorting & Cleanup
- Sort (Bubble Sort)
- Remove Duplicates

### Traversal
- Forward (`display()`) and Backward (`displayReverse()`)
- Function-Pointer Traversal
- Iterator-based Traversal
