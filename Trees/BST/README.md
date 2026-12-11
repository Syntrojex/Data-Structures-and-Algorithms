<h1 align="center">Binary Search Tree (BST)</h1>

A complete **Binary Search Tree implementation in C++** covering recursive insertion, search, deletion (all three cases), update, min/max, the three depth-first traversals, and two ways of doing level-order traversal.

## 📌 Overview

A Binary Search Tree is a binary tree where every node stores a value and up to two children. For every node, all values in its **left subtree are smaller** and all values in its **right subtree are larger**. This implementation ignores duplicate values.

```text
            [50]
           /    \
        [30]    [70]
        /  \    /  \
     [20] [40][60] [80]
```

Because of this ordering, an in-order traversal prints the values in sorted order, and search/insert/delete only follow one path from the root down to a leaf.

---

# 1. Node Structure

```cpp
struct Node {
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int data)
    {
        this->data = data;
        height = 0;
        left = right = NULL;
    }
};
```

- `data` → value stored in the node
- `height` → height field (initialised to `0`; the BST never maintains it, it is mainly there so the same node works for AVL)
- `left` / `right` → pointers to the child nodes (`NULL` when absent)

The tree itself only keeps one private member:

```cpp
Node* root;
```

- `root` → pointer to the top node (`NULL` when the tree is empty)

Most operations are written as a **public wrapper** (`insert`, `remove`, ...) that calls a **private recursive helper** (`add`, `remove`, ...) starting at `root`.

---

# 2. Helper Functions

<details>
<summary><b>clear(Node* current)</b> — Free every node</summary>

### Purpose

Deletes the whole tree using post-order logic (children first, then the node itself). Called by the destructor.

### Code

```cpp
void clear(Node* current)
{
    if (current == NULL)
    {
        return;
    }

    clear(current->left);
    clear(current->right);
    delete current;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>getHeight(Node* root)</b> — Height by recursion</summary>

### Purpose

Returns the height of the subtree in **nodes** (`NULL` → `0`, a single node → `1`). It recomputes the height by visiting the whole subtree; it does not use the stored `height` field.

### Code

```cpp
int getHeight(Node* root)
{
    if (root == NULL)
    {
        return 0;
    }

    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    return max(leftHeight, rightHeight) + 1;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>minNode(Node* temp)</b> — Leftmost node</summary>

### Purpose

Keeps going left until there is no left child. The smallest value of a BST is always the leftmost node.

### Code

```cpp
Node* minNode(Node* temp)
{
    while (temp->left != NULL)
    {
        temp = temp->left;
    }

    return temp;
}
```

### Complexity

- Time: `O(h)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>maxNode(Node* temp)</b> — Rightmost node</summary>

### Purpose

Keeps going right until there is no right child. The largest value of a BST is always the rightmost node.

### Code

```cpp
Node* maxNode(Node* temp)
{
    while (temp->right != NULL)
    {
        temp = temp->right;
    }

    return temp;
}
```

### Complexity

- Time: `O(h)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>calculateHeight(Node* temp)</b> — Store a node's height</summary>

### Purpose

Computes `1 + max(height of left, height of right)` using `getHeight()` and stores it in `temp->height`. It is a helper that no other function currently calls.

### Code

```cpp
void calculateHeight(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    temp->height = 1 + max(getHeight(temp->left), getHeight(temp->right));
}
```

### Complexity

- Time: `O(n)` (because `getHeight()` walks the subtrees)
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>printAtLevel(Node* root, int level)</b> — Print one level</summary>

### Purpose

Prints every node that is exactly `level` steps below `root`, counting `root` itself as level `1`. Used by `levelorderUsingHeight()`.

### Code

```cpp
void printAtLevel(Node* root, int level)
{
    if (root == NULL)
    {
        return;
    }

    if (level == 1)
    {
        cout << root->data << " ";
    }

    else if (level > 1)
    {
        printAtLevel(root->left, level - 1);
        printAtLevel(root->right, level - 1);
    }
}
```

### Complexity

- Time: `O(n)` worst case (it may visit every node above the requested level)
- Space: `O(h)` recursion stack

</details>

---
# 3. Constructor and Destructor

<details>
<summary><b>BST()</b> — Default constructor</summary>
<br>

```cpp
BST()
{
    root = NULL;
}
```

</details>

---

<details>
<summary><b>~BST()</b> — Destructor</summary>

### Purpose

Frees every node with `clear(root)` and resets `root` to `NULL`, so the tree never leaks memory.

### Code

```cpp
~BST()
{
    clear(root);
    root = NULL;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---

# 4. Insertion

<details>
<summary><b>add(Node* temp, int data)</b> — Recursive insert</summary>

### Purpose

Walks down the tree (smaller → left, larger → right) until it finds an empty (`NULL`) spot and creates the new node there. Each level re-attaches the returned child pointer. A value that already exists matches neither branch and is **ignored** (no duplicates).

### Code

```cpp
Node* add(Node* temp, int data)
{
    if (temp == NULL)
    {
        return new Node(data);
    }

    if (data < temp->data)
    {
        temp->left = add(temp->left, data);
    }

    else if (data > temp->data)
    {
        temp->right = add(temp->right, data);
    }

    return temp;
}
```

```text
Insert 35 into:        [50]
                      /    \
                   [30]    [70]
                      \
                      [40]

35 < 50 → left
35 > 30 → right
35 < 40 → left (NULL) → new node here

                   [30]
                      \
                      [40]
                      /
                    [35]
```

### Complexity

- Time: `O(h)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>insert(int data)</b> — Public insertion</summary>

### Purpose

Public wrapper: starts the recursive insert at `root` and stores the (possibly new) root back.

### Code

```cpp
void insert(int data)
{
    root = add(root, data);
}
```

### Complexity

- Time: `O(h)` — `O(log n)` on average, `O(n)` for a skewed tree (e.g. inserting already-sorted data)
- Space: `O(h)` recursion stack

</details>

---

# 5. Searching

<details>
<summary><b>search(Node* temp, int data) const</b> — Recursive search</summary>

### Purpose

Returns the node that holds `data`, or `NULL` if it is not in the tree. It compares with the current node and goes left or right, discarding half of the remaining path each step on a balanced tree.

### Code

```cpp
Node* search(Node* temp, int data) const
{
    if (temp == NULL || temp->data == data)
    {
        return temp;
    }

    if (data < temp->data)
    {
        return search(temp->left, data);
    }

    else
    {
        return search(temp->right, data);
    }
}
```

### Complexity

- Time: `O(h)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>search(int key)</b> — Public search</summary>

### Purpose

Public wrapper that starts the search at `root` and returns a `Node*` (or `NULL`).

### Code

```cpp
Node* search(int key)
{
    return search(root, key);
}
```

### Complexity

- Time: `O(h)` — `O(log n)` on average, `O(n)` worst case
- Space: `O(h)` recursion stack

</details>

---

<details>
<summary><b>getMin() / getMax()</b> — Smallest and largest value</summary>

### Purpose

Return the value of the leftmost / rightmost node using `minNode()` / `maxNode()`.

### Code

```cpp
int getMin()
{
    Node* min = minNode(root);

    return min->data;
}
```

```cpp
int getMax()
{
    Node* max = maxNode(root);

    return max->data;
}
```

### Complexity

- Time: `O(h)`
- Space: `O(1)`

### Note

Both functions dereference the result without a `NULL` check, so calling them on an **empty tree** is undefined behaviour.

</details>

---

# 6. Deletion

The recursive `remove()` first has to find the node, then handles four situations:

```text
Case 1: Leaf             Case 2: One child            Case 3: Two children
   [30]                     [30]                         [30]
   /  \                       \                          /    \
[20]  [40]  ← delete 20     [40] ← delete 30         [20]    [50] ← delete 30
                              \                              /    \
 Just delete it.            [50]                         [40]    [60]
                          Replace 30 with 40.
                                                     Successor = smallest of right
                                                     subtree = 40. Copy 40 into the
                                                     node, then delete the old 40
                                                     from the right subtree.
```

<details>
<summary><b>remove(Node* temp, int key)</b> — Recursive delete</summary>

### Purpose

Finds `key` and removes it according to its case: **leaf** (delete and return `NULL`), **only left child** or **only right child** (delete the node and return that child so the parent re-links to it), or **two children** (copy the in-order successor — the minimum of the right subtree — into the node, then remove that successor from the right subtree).

### Code

```cpp
Node* remove(Node* temp, int key)
{
    if (temp == NULL)
    {
        return NULL;
    }

    if (temp->data == key)
    {
        // Case-1: Leaf Node
        if (temp->left == NULL && temp->right == NULL)
        {
            delete temp;
            return NULL;
        }

        // Case-2(a): Left Child Exist
        if (temp->left != NULL && temp->right == NULL)
        {
            Node* temp1 = temp->left;

            delete temp;
            return temp1;
        }

        // Case-2(b): Right Child Exists
        if (temp->left == NULL && temp->right != NULL)
        {
            Node* temp1 = temp->right;

            delete temp;
            return temp1;
        }

        // Case-3: Both Childs Exists
        if (temp->left != NULL && temp->right != NULL)
        {
            Node* successor = minNode(temp->right);  // Kio k right side ka min Node Successor bane ga

            temp->data = successor->data;

            temp->right = remove(temp->right, successor->data);
        }
    }

    if (key < temp->data)
    {
        temp->left = remove(temp->left, key);
    }

    else if (key > temp->data)
    {
        temp->right = remove(temp->right, key);
    }

    return temp;
}
```

### Note

After the two-children case copies the successor's value, the code falls through to the `key < temp->data` / `key > temp->data` checks. Since the node now holds a larger value than `key`, it searches the left subtree once for a value that is not there, which changes nothing (only a small amount of extra work).

### Complexity

- Time: `O(h)` — `O(log n)` on average, `O(n)` worst case
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>remove(int key)</b> — Public deletion</summary>

### Purpose

Public wrapper: calls the recursive `remove()` and stores the new root (the root itself may be the deleted node). Removing a value that does not exist leaves the tree unchanged.

### Code

```cpp
void remove(int key)
{
    root = remove(root, key);
}
```

### Complexity

- Time: `O(h)`
- Space: `O(h)` recursion stack

</details>

---

# 7. Update

<details>
<summary><b>update(Node* temp, int oldVal, int newVal)</b> — Recursive update</summary>

### Purpose

Searches for `oldVal` the same way `search()` does and overwrites its `data` with `newVal`. If `oldVal` is not found nothing happens.

### Code

```cpp
Node* update(Node* temp, int oldVal, int newVal)
{
    if (temp == NULL)
    {
        return NULL;
    }

    if (temp->data == oldVal)
    {
        temp->data = newVal;
    }

    else if (oldVal < temp->data)
    {
        temp->left = update(temp->left, oldVal, newVal);
    }

    else
    {
        temp->right = update(temp->right, oldVal, newVal);
    }

    return temp;
}
```

### Note

The node is changed **in place** — it is not removed and re-inserted. If `newVal` does not fit at that position (for example it is larger than a value in the left subtree), the BST ordering rule is broken. A safe update would be `remove(oldVal)` followed by `insert(newVal)`.

### Complexity

- Time: `O(h)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>update(int oldVal, int newVal)</b> — Public update</summary>

### Purpose

Public wrapper around the recursive `update()`.

### Code

```cpp
void update(int oldVal, int newVal)
{
    root = update(root, oldVal, newVal);
}
```

### Complexity

- Time: `O(h)`
- Space: `O(h)` recursion stack

</details>

---

# 8. Depth-First Traversals

All three visit every node exactly once. They only differ in *when* the current node is printed.

```text
        [2]
       /   \
     [1]   [3]

Inorder   (Left, Root, Right) → 1 2 3   (sorted order)
Preorder  (Root, Left, Right) → 2 1 3
Postorder (Left, Right, Root) → 1 3 2
```

<details>
<summary><b>inorder(Node* temp)</b> — Left, Root, Right</summary>

### Purpose

Prints the left subtree, then the node, then the right subtree. On a BST this prints the values in **ascending order**.

### Code

```cpp
void inorder(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    inorder(temp->left);
    cout << temp->data << " ";
    inorder(temp->right);
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>preorder(Node* temp)</b> — Root, Left, Right</summary>

### Purpose

Prints the node first, then the left and right subtrees. Useful for copying a tree because parents come before children.

### Code

```cpp
void preorder(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    cout << temp->data << " ";
    preorder(temp->left);
    preorder(temp->right);
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>postorder(Node* temp)</b> — Left, Right, Root</summary>

### Purpose

Prints both subtrees first and the node last. Useful for deleting a tree because children come before parents (the same order `clear()` uses).

### Code

```cpp
void postorder(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    postorder(temp->left);
    postorder(temp->right);
    cout << temp->data << " ";
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---
<details>
<summary><b>displayInorder() / displayPreorder() / displayPostorder()</b> — Public traversals</summary>

### Purpose

Public wrappers that start the matching private traversal at `root`.

### Code

```cpp
void displayInorder()
{
    inorder(root);
}

void displayPostorder()
{
    postorder(root);
}

void displayPreorder()
{
    preorder(root);
}
```

### Complexity

- Time: `O(n)`
- Space: `O(h)` recursion stack

</details>

---

# 9. Level-Order Traversal

Level-order prints the tree row by row, from top to bottom and left to right.

```text
        [2]
       /   \
     [1]   [3]

Level 1: 2
Level 2: 1 3
```

<details>
<summary><b>levelorderUsingQueue()</b> — Breadth-first search with a queue</summary>

### Purpose

Pushes the root into a queue; then repeatedly takes the front node, prints it, and pushes its left and right children. Nodes leave the queue in level order.

### Code

```cpp
void levelorderUsingQueue()
{
    queue<Node*> q1;

    q1.push(root);

    while (!q1.empty())
    {
        Node* current = q1.front();
        q1.pop();

        cout << current->data << " ";

        if (current->left != nullptr)
        {
            q1.push(current->left);
        }

        if (current->right != nullptr)
        {
            q1.push(current->right);
        }
    }
}
```

### Complexity

- Time: `O(n)`
- Space: `O(w)` where `w` is the maximum width of the tree (up to `O(n)`)

### Note

There is no empty-tree check, so calling it on an empty tree pushes `NULL` and then dereferences it.

</details>

---

<details>
<summary><b>levelorderUsingHeight()</b> — Level by level using height and printAtLevel()</summary>

### Purpose

Computes the tree height `h`, then calls `printAtLevel(root, i)` once for each level number `i`.

### Code

```cpp
void levelorderUsingHeight()
{
    // sab se phele max height nikal li yani root ki 
    int h = getHeight(root);

    for (int i = 0;i < h;i++)
    {
        printAtLevel(root, i);
    }
}
```

### Complexity

- Time: `O(n · h)` — `O(n²)` for a skewed tree (one `O(n)` `printAtLevel()` call per level, plus the `O(n)` `getHeight()`)
- Space: `O(h)` recursion stack

### Note

`printAtLevel()` counts levels from `1`, but the loop runs `i = 0 … h-1`. Level `0` prints nothing and the **last level (`h`) is never printed**. Starting the loop at `1` and running while `i <= h` would fix this.

</details>

---

# 10. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `Node()` | Node |
| 2 | `clear()` | Helper |
| 3 | `getHeight()` | Helper |
| 4 | `minNode()` | Helper |
| 5 | `maxNode()` | Helper |
| 6 | `calculateHeight()` | Helper |
| 7 | `printAtLevel()` | Helper |
| 8 | `BST()` | Constructor |
| 9 | `~BST()` | Destructor |
| 10 | `add()` / `insert()` | Insertion |
| 11 | `search()` (private + public) | Searching |
| 12 | `getMin()` | Searching |
| 13 | `getMax()` | Searching |
| 14 | `remove()` (private + public) | Deletion |
| 15 | `update()` (private + public) | Update |
| 16 | `inorder()` / `displayInorder()` | Traversal |
| 17 | `preorder()` / `displayPreorder()` | Traversal |
| 18 | `postorder()` / `displayPostorder()` | Traversal |
| 19 | `levelorderUsingQueue()` | Level-order |
| 20 | `levelorderUsingHeight()` | Level-order |

---

# 11. Complexity Cheat Sheet

`h` = height of the tree. For a reasonably balanced BST `h ≈ log n`; for a skewed BST `h = n`. A plain BST does **not** guarantee balance, so the worst case is `O(n)`.

| Operation | Average | Worst Case |
|---|---:|---:|
| `insert()` | `O(log n)` | `O(n)` |
| `search()` | `O(log n)` | `O(n)` |
| `remove()` | `O(log n)` | `O(n)` |
| `update()` | `O(log n)` | `O(n)` |
| `getMin()` / `getMax()` | `O(log n)` | `O(n)` |
| `displayInorder()` / `Preorder()` / `Postorder()` | `O(n)` | `O(n)` |
| `levelorderUsingQueue()` | `O(n)` | `O(n)` |
| `levelorderUsingHeight()` | `O(n log n)` | `O(n²)` |
| `getHeight()` / `calculateHeight()` | `O(n)` | `O(n)` |
| Destructor | `O(n)` | `O(n)` |

---

# 12. Important Concepts

- Left subtree values are **smaller**, right subtree values are **larger** than the node — this rule is what makes search fast.
- Inorder traversal of a BST gives **sorted output**.
- Duplicates are ignored by `insert()`.
- Insert, search and delete cost `O(h)`, not `O(log n)`: the tree is not self-balancing, so inserting sorted data creates a linked-list-shaped tree with `h = n`.
- Deleting a node with two children uses the **in-order successor** (minimum of the right subtree). The in-order predecessor (maximum of the left subtree) would work equally well.
- Each recursive helper returns the (possibly new) subtree root, and the caller re-assigns it (`temp->left = remove(temp->left, key)`). This is how deleted nodes get unlinked.
- The `height` field in `Node` is not maintained by the BST; `getHeight()` recomputes the height every time.
- The self-balancing version of this tree is the AVL tree (see `Trees/AVL`).

---

# 13. Operation Categories

### Structure
- Node
- Helper Functions (`clear`, `getHeight`, `minNode`, `maxNode`, `calculateHeight`, `printAtLevel`)

### Construction & Memory
- Default Constructor
- Destructor

### Modification
- Insertion (`insert`)
- Deletion (`remove`)
- Update (`update`)

### Searching
- `search()`
- `getMin()`
- `getMax()`

### Traversal
- Inorder
- Preorder
- Postorder
- Level-order (queue based and height based)
