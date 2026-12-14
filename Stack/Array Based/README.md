<h1 align="center">Array Based Stack</h1>

A complete **Array Based Stack in C++**. It has a fixed capacity, handles overflow and underflow, has a custom iterator, and has a menu-driven `main()`.

## 📌 Overview

A Stack is a linear data structure that follows the **LIFO** (Last In, First Out) rule. You add and remove elements at only one end. This end is called the **top**.

In this version, the stack lives inside an array created at run time. The variable `top` stores the index of the last pushed element. When the stack is empty, `top` is `-1`.

```text
 index   value
   4     [    ]   ← free
   3     [    ]   ← free
   2     [ 30 ]   ← top (top = 2)
   1     [ 20 ]
   0     [ 10 ]

capacity = 5, count = 3
```

Push moves up (`top++`). Pop moves down (`top--`). Pop does not erase anything. The slot is just treated as free.

---

# 1. Stack Members

```cpp
class Stack {
private:
	int* arr;
	int top;
	int count;
	int capacity;
```

- `arr` → the array that holds the elements (created at run time)
- `top` → index of the top element (`-1` means the stack is empty)
- `count` → how many elements are stored now
- `capacity` → the most elements the stack can hold

---

# 2. Custom Iterator

<details>
<summary><b>Iterator Constructor</b></summary>

Stores the pointer where the traversal starts.

```cpp
class Iterator {
    int* current;
public:

    Iterator(int* curr)
    {
        current = curr;
    }
```

</details>

---

<details>
<summary><b>operator*()</b> — Dereference</summary>

Returns a reference to the element that the iterator points to.

```cpp
int& operator*()
{
    return *current;
}
```

</details>

---

<details>
<summary><b>operator++()</b> — Move forward (towards the bottom)</summary>

Moves the iterator **backward** in the array. The top is at the highest index, and the traversal goes from Top to Bottom.

```cpp
Iterator& operator++()
{
    current--; // bcz array me backward jana ha
    return*this;
}
```

```text
[10] [20] [30]
            ↑
            it

++it

[10] [20] [30]
       ↑
       it
```

</details>

---

<details>
<summary><b>operator!=(), begin(), end()</b> — Compare and mark the start and end</summary>
<br>

```cpp
bool operator !=(const Iterator& other)
{
    if (current != other.current)
    {
        return true;
    }
    return false;
}

Iterator begin()
{
    return Iterator(&arr[top]);
}

Iterator end()
{
    return Iterator(&arr[-1]);
}
```

- `begin()` points to the top element.
- `end()` points one position **before** index `0`. So the loop stops after the bottom element.

Together they let you write this loop:

```cpp
for (auto it = s1.begin(); it != s1.end(); ++it)
    cout << *it << " ";
```

</details>

---

# 3. Constructors & Destructor

<details>
<summary><b>Stack()</b> — Default constructor</summary>

### Purpose

Creates an empty stack. The default capacity is `5`.

### Code

```cpp
Stack()
{
    capacity = 5;
    top = -1;
    arr = new int[capacity];
    count = 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)` (creates a fixed array of 5)

</details>

---

<details>
<summary><b>Stack(int capacity)</b> — Parameterized constructor</summary>

### Purpose

Creates an empty stack. It can hold up to `capacity` elements.

### Code

```cpp
Stack(int capacity)
{
    this->capacity = capacity;
    top = -1;
    arr = new int[capacity];
    count = 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(capacity)`

</details>

---

<details>
<summary><b>~Stack()</b> — Free the array</summary>

### Purpose

Frees the array that was created at run time.

### Code

```cpp
~Stack()
{
    delete[] arr;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 4. State Checks

<details>
<summary><b>isEmpty()</b> — Check if the stack is empty (underflow)</summary>

### Purpose

Returns `true` when the stack has no elements.

### Code

```cpp
bool isEmpty()
{
    return top == -1;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>isFull()</b> — Check if the stack is full (overflow)</summary>

### Purpose

Returns `true` when `top` is at the last valid index.

### Code

```cpp
bool isFull()
{
    return top == capacity - 1;
}
```

```text
capacity = 3

[10] [20] [30]
            ↑
          top = 2 = capacity - 1  → full
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getElementCount()</b> — How many elements</summary>

### Purpose

Returns how many elements are in the stack now.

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

Adds `value` on top of the stack. If the stack is full, it prints `Stack Overflow` and changes nothing.

### Code

```cpp
void push(int value)
{
    if (isFull())
    {
        cout << "Stack Overflow" << endl;
        return;
    }
    top++;
    arr[top] = value;
    count++;
}
```

```text
push(40)

Before: [10] [20] [30] [  ] [  ]     top = 2
After : [10] [20] [30] [40] [  ]     top = 3
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>pop()</b> — Remove from top</summary>

### Purpose

Prints and removes the top element. If the stack is empty, it prints an underflow message instead. It does not return anything.

### Code

```cpp
void pop()
{
    if (isEmpty())
    {
        cout << "Stack Underflow! Stack khali hai." << endl;
        return;
    }
    cout << "Popped element: " << arr[top] << endl;
    top--;
    count--;
}
```

```text
pop()

Before: [10] [20] [30] [40] [  ]     top = 3
After : [10] [20] [30] [40] [  ]     top = 2   (40 is now ignored)
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>peek()</b> — Read the top element</summary>

### Purpose

Returns the top element without removing it. If the stack is empty, it prints an underflow message and returns `-1`.

### Code

```cpp
int peek()
{
    if (isEmpty())
    {
        cout << "Stack Underflow! Stack khali hai." << endl;
        return -1;
    }
    return arr[top];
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

Prints every element. It starts at the top and goes down to index `0`.

### Code

```cpp
void display()
{
    if (isEmpty())
    {
        cout << "Stack Underflow! Stack khali hai." << endl;
        return;
    }

    cout << "\nStack is: " << endl;
    for (int i = top; i >= 0; i--)
    {
        cout << arr[i] << endl;
    }
    cout << endl;
}
```

```text
Stack is:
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

Asks for the capacity and creates the stack. Then it repeats these steps: show the menu, check the choice (`0`–`6`), and call the matching function. It stops when the user selects `0`.

```cpp
int main()
{
    int cap;
    cout << "Enter Stack Capacity: ";
    cin >> cap;

    Stack s1(cap);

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
| 1 | `Iterator` (ctor, `*`, `++`, `!=`) | Custom Iterator |
| 2 | `begin()` / `end()` | Custom Iterator |
| 3 | `Stack()` | Constructor |
| 4 | `Stack(int capacity)` | Constructor |
| 5 | `~Stack()` | Destructor |
| 6 | `isEmpty()` | State Check |
| 7 | `isFull()` | State Check |
| 8 | `getElementCount()` | State Check |
| 9 | `push()` | Core Operation |
| 10 | `pop()` | Core Operation |
| 11 | `peek()` | Core Operation |
| 12 | `display()` | Display |
| 13 | `menu()` | Driver |
| 14 | `main()` | Driver |

---

# 9. Complexity Cheat Sheet

| Operation | Time |
|---|---:|
| `isEmpty()` | `O(1)` |
| `isFull()` | `O(1)` |
| `getElementCount()` | `O(1)` |
| `push()` | `O(1)` |
| `pop()` | `O(1)` |
| `peek()` | `O(1)` |
| `display()` | `O(n)` |
| Iterator traversal | `O(n)` |
| Constructor | `O(1)` |
| Destructor | `O(1)` |

Space: the stack uses `O(capacity)` memory. Every operation needs only `O(1)` extra space.

---

# 10. Important Concepts

- **LIFO** — the last element pushed is the first element popped.
- `top == -1` means the stack is empty. `top == capacity - 1` means the stack is full.
- The capacity is **fixed** when you create the stack. If you push onto a full stack, it prints `Stack Overflow` and does nothing. The array never grows.
- `pop()` does not erase the value. It only moves `top` down. The next `push()` overwrites the old slot.
- `peek()` returns `-1` on an empty stack. So `-1` also works as an error marker.
- The iterator walks **backward** through the array. This gives Top → Bottom order, the same as `display()`.
- The class owns a raw `new[]` array, but it has no copy constructor and no copy assignment. So if you copy a `Stack`, both copies share the same array (Rule of Three).

---

# 11. Operation Categories

### Structure
- Array, `top`, `count`, `capacity`
- Custom Iterator

### Construction & Memory
- Default Constructor (capacity 5)
- Parameterized Constructor
- Destructor

### State Checks
- `isEmpty()`
- `isFull()`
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
