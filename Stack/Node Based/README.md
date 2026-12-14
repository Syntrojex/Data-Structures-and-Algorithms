<h1 align="center">Node Based Stack</h1>

A complete **Linked-List based Stack in C++**. It grows as needed, handles underflow, has a custom iterator, and has a menu-driven `main()`.

## 📌 Overview

A Stack is a linear data structure that follows the **LIFO** (Last In, First Out) rule. In this version, every element is a node. The **top of the stack is the head of the linked list**. So push and pop both work at the head, and both take constant time.

```text
Head (top)
 ↓
[30 | •] → [20 | •] → [10 | •] → NULL
```

There is no fixed capacity. The stack grows as long as memory is available. So there is no overflow check.

---

# 1. Node Structure

```cpp
class Node {
public:
    int data;
    Node* next;

    Node(int data) 
    {
        this->data = data;
        next = NULL;
    }

    ~Node() {}
};
```

- `data` → the value stored in the node
- `next` → a pointer to the node below it (`NULL` for the bottom node)

The stack itself keeps only two private members:

```cpp
Node* head;
int count;
```

- `head` → a pointer to the top node (`NULL` when the stack is empty)
- `count` → how many nodes are in the stack now

---

# 2. Custom Iterator

<details>
<summary><b>Iterator Constructor</b></summary>

Stores the node where the traversal starts.

```cpp
Iterator(Node* curr) 
{
    current = curr;
}
```

</details>

---

<details>
<summary><b>operator*()</b> — Dereference</summary>

Returns the data of the current node.

```cpp
int& operator*() 
{
    return current->data;
}
```

</details>

---

<details>
<summary><b>operator++()</b> — Move forward (towards the bottom)</summary>

Moves the iterator to the next node. This is one step down the stack.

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
[30] → [20] → [10] → NULL
 ↑
it

++it

[30] → [20] → [10] → NULL
         ↑
         it
```

</details>

---

<details>
<summary><b>operator!=(), begin(), end()</b> — Compare and mark the start and end</summary>
<br>

```cpp
bool operator!=(const Iterator& other)
{
    return current != other.current;
}

Iterator begin() 
{
    return Iterator(head);
}

Iterator end() 
{
    return Iterator(NULL);
}
```

Together they let you write this loop:

```cpp
for (auto it = s1.begin(); it != s1.end(); ++it)
    cout << *it << " ";
```

</details>

---

# 3. Constructor & Destructor

<details>
<summary><b>Stack()</b> — Default constructor</summary>

### Purpose

Creates an empty stack.

### Code

```cpp
Stack() 
{
    head = NULL;
    count = 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>~Stack()</b> — Free every node</summary>

### Purpose

Goes from the top to the bottom and deletes each node. Before each delete, it saves the next pointer.

### Code

```cpp
~Stack() 
{
    Node* current = head;
    while (current != NULL) 
    {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}
```

```text
[30] → [20] → [10] → NULL

delete 30
delete 20
delete 10
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 4. State Checks

<details>
<summary><b>isEmpty()</b> — Check if the stack is empty (underflow)</summary>

### Purpose

Returns `true` when the stack has no nodes.

### Code

```cpp
bool isEmpty() {
    return head == NULL;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getElementCount()</b> — How many elements</summary>

### Purpose

Returns the stored `count`. It does not walk through the list.

### Code

```cpp
int getElementCount() 
{
    return count;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 5. Core Operations

<details>
<summary><b>push()</b> — Add on top</summary>

### Purpose

Creates a new node. It links the new node in front of the current head. Then it makes the new node the head.

### Code

```cpp
void push(int value) 
{
    Node* newNode = new Node(value);
    newNode->next = head;
    head = newNode;
    count++;
}
```

```text
push(40)

Before: head → [30] → [20] → [10] → NULL

Step 1: [40] → [30] → [20] → [10] → NULL   (newNode->next = head)
Step 2: head → [40] → [30] → [20] → [10] → NULL
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>pop()</b> — Remove from top</summary>

### Purpose

Removes the head node and frees its memory. If the stack is empty, it prints an underflow message. It does not return anything. After deleting, it prints a success message.

### Code

```cpp
void pop() 
{
    if (isEmpty()) 
    {
        cout << "Stack Underflow! Stack is Empty." << endl;
        return;
    }

    Node* temp = head;
    head = head->next;
    delete temp;
    count--;
    cout << "Element popped successfully." << endl;
}
```

```text
pop()

Before: head → [40] → [30] → [20] → NULL
                 ↑
                temp

After : head → [30] → [20] → NULL      ([40] deleted)
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>peek()</b> — Read the top element</summary>

### Purpose

Returns the data of the head without removing it. If the stack is empty, it prints an underflow message and returns `-1`.

### Code

```cpp
int peek() 
{
    if (isEmpty()) 
    {
        cout << "Stack Underflow! Stack khali hai." << endl;
        return -1;
    }
    return head->data; // Top element hamesha head par hota hai
}
```

The code uses `-1` as an error value. So you cannot tell a real stored `-1` from an empty stack.

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 6. Display

<details>
<summary><b>display()</b> — Print from top to bottom</summary>

### Purpose

Goes from `head` to the end of the list. It prints each value on its own line.

### Code

```cpp
void display() 
{
    if (isEmpty()) 
    {
        cout << "Stack Underflow! Stack khali hai." << endl;
        return;
    }

    cout << "\nStack is (Top to Bottom): " << endl;
    Node* temp = head;
    while (temp != NULL) 
    {
        cout << temp->data << endl;
        temp = temp->next;
    }
}
```

```text
Stack is (Top to Bottom):
30
20
10
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

# 7. Menu & Driver

<details>
<summary><b>menu()</b> — Show the options</summary>

```cpp
void menu() 
{
    cout << "\n===== STACK MENU =====" << endl;
    cout << "0. Exit" << endl;
    cout << "1. Push" << endl;
    cout << "2. Pop" << endl;
    cout << "3. Peek" << endl;
    cout << "4. Get Count" << endl;
    cout << "5. Display" << endl;
    cout << "6. Display Using Iterator" << endl;
}
```

</details>

---

<details>
<summary><b>main()</b> — Interactive driver</summary>

Creates an empty stack. Then it repeats these steps: show the menu, check the choice (`0`–`6`), and call the matching function. It stops when the user selects `0`.

```cpp
int main() 
{
    Stack s1;
    int choice = -1;

    while (choice != 0) 
    {
        menu();
        do
        {
            cout << "Enter Your choice (0-6): ";
            cin >> choice;

            if (choice < 0 || choice > 6) 
            {
                cerr << "ERROR: Invalid Choice!" << endl;
            }
        } while (choice < 0 || choice > 6);

        switch (choice) 
        {
        case 0:
            cout << "Exited Successfully." << endl;
            return 0;

        case 1: 
        {
            int val;
            cout << "Enter Value to Push: ";
            cin >> val;
            s1.push(val);
            break;
        }

        case 2:
            s1.pop();
            break;

        case 3: 
        {
            int p = s1.peek();
            if (p != -1) 
            {
                cout << "Top Element is: " << p << endl;
            }
            break;
        }

        case 4:
            cout << "Total Elements in Stack: " << s1.getElementCount() << endl;
            break;

        case 5:
            s1.display();
            break;

        case 6:
            cout << "Traversing Stack using Iterator (Top to Bottom): " << endl;
            for (auto it = s1.begin(); it != s1.end(); ++it) 
            {
                cout << *it << " ";
            }
            cout << endl;
            break;

        default:
            cout << "Invalid Input" << endl;
        }
    }

    return 0;
}
```

</details>

---

# 8. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `Node()` / `~Node()` | Node |
| 2 | `Iterator` (ctor, `*`, `++`, `!=`) | Custom Iterator |
| 3 | `begin()` / `end()` | Custom Iterator |
| 4 | `Stack()` | Constructor |
| 5 | `~Stack()` | Destructor |
| 6 | `isEmpty()` | State Check |
| 7 | `getElementCount()` | State Check |
| 8 | `push()` | Core Operation |
| 9 | `pop()` | Core Operation |
| 10 | `peek()` | Core Operation |
| 11 | `display()` | Display |
| 12 | `menu()` | Driver |
| 13 | `main()` | Driver |

---

# 9. Complexity Cheat Sheet

| Operation | Time |
|---|---:|
| `isEmpty()` | `O(1)` |
| `getElementCount()` | `O(1)` |
| `push()` | `O(1)` |
| `pop()` | `O(1)` |
| `peek()` | `O(1)` |
| `display()` | `O(n)` |
| Iterator traversal | `O(n)` |
| Constructor | `O(1)` |
| Destructor | `O(n)` |

Space: the stack uses `O(n)` memory (one node for each element). Every operation needs only `O(1)` extra space.

---

# 10. Important Concepts

- **LIFO** — the last element pushed is the first element popped.
- The **top is the head** of the list. So `push()` and `pop()` never need to walk through the list.
- `head == NULL` means the stack is empty. There is no `isFull()` because the stack grows as needed.
- `pop()` really frees the node (`delete temp`). An array stack is different: it only ignores the slot.
- `peek()` returns `-1` on an empty stack. So `-1` also works as an error marker.
- The iterator follows the `next` pointers. This gives Top → Bottom order, the same as `display()`.
- Compare this with the array version. There is no capacity limit and no overflow. But each element needs extra memory for the `next` pointer.
- The class owns raw pointers, but it has no copy constructor and no copy assignment. So if you copy a `Stack`, the same nodes get deleted twice (Rule of Three).

---

# 11. Operation Categories

### Structure
- Node
- Custom Iterator

### Construction & Memory
- Default Constructor
- Destructor

### State Checks
- `isEmpty()`
- `getElementCount()`

### Core Stack Operations
- `push()`
- `pop()`
- `peek()`

### Traversal & Display
- `display()`
- Iterator-based Traversal

### Driver
- `menu()`
- `main()`
