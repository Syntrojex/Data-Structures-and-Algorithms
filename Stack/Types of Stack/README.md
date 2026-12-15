<h1 align="center">Types of Stack</h1>

A set of **special Stacks in C++**. They use the STL `stack` container. They are a **Max Stack** and a **Min Stack**. Both can return the current maximum or minimum in `O(1)` time.

## 📌 Overview

A normal stack can only look at its top element. To find the largest (or smallest) element, you must scan the whole stack. This takes `O(n)` time. Both classes solve this with a **helper stack**. The helper stack always keeps the current largest (or smallest) value on its top.

```text
mainStack      maxStack
 top → [ 2 ]    top → [ 7 ]
       [ 2 ]          [ 5 ]
       [ 7 ]
       [ 3 ]
       [ 5 ]

getMax() = maxStack.top() = 7
```

Each class has two stacks:

| Stack | Job |
|---|---|
| `mainStack` | Holds every pushed value (normal stack behaviour) |
| `maxStack` / `minStack` | Holds only the values that were a new max / min (or equal to it) at the time of push |

`MaxStack` and `MinStack` are the same, except for one comparison (`<=` vs `>=`) and the name of the getter function.

---

# 1. Class Structure

```cpp
class MaxStack
{
public:
    stack<int> maxStack;
    stack<int> mainStack;
};
```

- `mainStack` → stores all the elements
- `maxStack` → stores the maximums found so far (the top is the current maximum)

In `MinStack`, the helper stack is named `minStack`. Its top is the current minimum.

---

# 2. Constructor

<details>
<summary><b>MaxStack() / MinStack()</b> — Create empty stacks</summary>
<br>

```cpp
MaxStack()
{
    // Dono stacks automatically empty create ho jayenge
}
```

STL stacks start empty. So the constructor has nothing to do.

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 3. Push

<details>
<summary><b>MaxStack::push(int value)</b> — Push and update the maximum</summary>

### Purpose

Pushes `value` on `mainStack`. If `maxStack` is empty, or `value` is greater than or equal to the current maximum, it also pushes `value` on `maxStack`.

### Code

```cpp
void push(int value)
{
    mainStack.push(value);

    if (maxStack.empty() || maxStack.top() <= value)
    {
        maxStack.push(value);
    }
}
```

### Why `<=` and not `<`

The code also stores equal values. Say you push the maximum `7` two times. Both copies go on `maxStack`. Then, if you pop one `7`, the maximum is not lost, because the other `7` is still in the stack.

### Complexity

- Time: `O(1)`
- Space: `O(1)` per call (`O(n)` overall in the worst case)

</details>

---

<details>
<summary><b>MinStack::push(int value)</b> — Push and update the minimum</summary>

### Code

```cpp
void push(int value)
{
    mainStack.push(value);

    if (minStack.empty() || minStack.top() >= value)
    {
        minStack.push(value);
    }
}
```

The idea is the same. Only the comparison is reversed. The code stores a value in `minStack` when the value is **smaller than or equal to** the current minimum.

### Complexity

- Time: `O(1)`
- Space: `O(1)` per call

</details>

---

# 4. Pop

<details>
<summary><b>MaxStack::pop()</b> — Remove the top and update the maximum</summary>

### Purpose

Removes the top of `mainStack`. If the removed value equals the current maximum, it also removes that value from `maxStack`. Then the previous maximum becomes the top again.

### Code

```cpp
void pop()
{
    if (mainStack.empty())
    {
        cout << "Stack is Empty" << endl;
        return;
    }

    int poppedValue = mainStack.top();
    mainStack.pop();

    if (poppedValue == maxStack.top())
    {
        maxStack.pop();
    }
}
```

### Important

- If you pop an empty stack, it prints `Stack is Empty` and returns. It changes nothing.
- Some values were never pushed on `maxStack` (they were smaller than the maximum). The code removes these values from `mainStack` only.

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>MinStack::pop()</b> — Remove the top and update the minimum</summary>

### Code

```cpp
void pop()
{
    if (mainStack.empty())
    {
        cout << "Stack is Empty" << endl;
        return;
    }

    int poppedValue = mainStack.top();
    mainStack.pop();

    if (poppedValue == minStack.top())
    {
        minStack.pop();
    }
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 5. Top

<details>
<summary><b>top()</b> — Return the top element of the main stack</summary>

### Code

```cpp
int top()
{
    if (mainStack.empty())
    {
        cout << "Stack is Empty" << endl;
        return -1;
    }

    return mainStack.top();
}
```

### Return Value

- The top element of `mainStack`
- `-1` (with a message) if the stack is empty

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 6. getMax() / getMin()

<details>
<summary><b>MaxStack::getMax()</b> — Current maximum in O(1)</summary>

### Code

```cpp
int getMax()
{
    if (maxStack.empty())
    {
        cout << "Stack is Empty" << endl;
        return -1;
    }

    return maxStack.top();
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>MinStack::getMin()</b> — Current minimum in O(1)</summary>

### Code

```cpp
int getMin()
{
    if (minStack.empty())
    {
        cout << "Stack is Empty" << endl;
        return -1;
    }

    return minStack.top();
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 7. Step-by-Step Trace (Max Stack)

The `main()` pushes `5, 3, 7, 2, 2` and then pops two times.

```text
push(5)  mainStack: 5            maxStack: 5          (empty → push)
push(3)  mainStack: 5 3          maxStack: 5          (5 <= 3 false)
push(7)  mainStack: 5 3 7        maxStack: 5 7        (5 <= 7 true)
push(2)  mainStack: 5 3 7 2      maxStack: 5 7        (7 <= 2 false)
push(2)  mainStack: 5 3 7 2 2    maxStack: 5 7        (7 <= 2 false)

top() = 2, getMax() = 7

pop()    removes 2, 2 != 7  →  maxStack unchanged
         top() = 2, getMax() = 7

pop()    removes 2, 2 != 7  →  maxStack unchanged
         top() = 7, getMax() = 7
```

Now do one more `pop()`. The value `7` leaves `mainStack`. It equals `maxStack.top()`, so it leaves `maxStack` too. Then `getMax()` returns `5`.

The Min Stack works the same way. Only the comparison is reversed.

---

# 8. Complete Function Checklist

| Function | Class | Purpose |
|---|---|---|
| `push(value)` | both | Push on main stack, update helper if needed |
| `pop()` | both | Pop main stack, update helper if needed |
| `top()` | both | Top of main stack |
| `getMax()` | `MaxStack` | Current maximum |
| `getMin()` | `MinStack` | Current minimum |

---

# 9. Complexity Cheat Sheet

| Operation | Time | Space |
|---|---|---|
| `push()` | `O(1)` | `O(1)` |
| `pop()` | `O(1)` | `O(1)` |
| `top()` | `O(1)` | `O(1)` |
| `getMax()` / `getMin()` | `O(1)` | `O(1)` |
| Total storage | - | `O(n)` (two stacks) |

---

# 10. Important Concepts

- **Auxiliary stack:** the helper stack uses extra memory (`O(n)` in the worst case). In return, each query takes only `O(1)` time.
- **Duplicates matter:** you must store equal values in the helper stack (`<=` / `>=`). If you do not, popping one copy of the maximum would wrongly remove the maximum.
- **Pop only when equal:** remove a value from the helper stack only if it equals the top of the helper stack. Smaller values (for Max) or larger values (for Min) were never stored there.
- **Empty stack:** all functions print `Stack is Empty` and return `-1`. The function `pop()` just returns early. You cannot tell this `-1` from a real stored `-1`.
- Both stacks are `public` members in the code. So outside code can change them directly. This can break the rule that the helper stack must always follow.

---

# 11. Operation Categories

### Modification
- `push()`
- `pop()`

### Access
- `top()`
- `getMax()` (Max Stack)
- `getMin()` (Min Stack)

### Drivers
- `main()` in each file
