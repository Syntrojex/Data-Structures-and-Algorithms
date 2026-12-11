<h1 align="center">Binary Search Tree (BST)</h1>

A complete **Binary Search Tree implementation in C++** covering recursive insertion, search, deletion (all three cases), update, min/max, the three depth-first traversals, and two ways of doing level-order traversal.

## 📌 Overview

A Binary Search Tree is a binary tree in which each node stores a value and can have up to two children. For every node, all values in its **left subtree are smaller** and all values in its **right subtree are larger**. Duplicate values are ignored.

```text
            [50]
           /    \
        [30]    [70]
        /  \    /  \
     [20] [40][60] [80]
```

Because of this rule, an in-order traversal prints values in sorted order. Search, insertion, and deletion follow only one path from the root to find a value.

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

- `data` → stores the value of the node.
- `height` → stores the height of the node (initially `0`). The BST does not update this field. It is mainly included for AVL tree use.
- `left` / `right` → pointers to the left and right child nodes (`NULL` if there is no child).

The tree itself only keeps one private member:

```cpp
Node* root;
```

- `root` → points to the first node of the tree (`NULL` when the tree is empty).

Most functions have a **public wrapper** (`insert`, `remove`, ...) that calls a **private recursive helper** (`add`, `remove`, ...) starting from `root`.

---

# 2. Helper Functions

\<details>
\<summary>\<b>clear(Node\* current)\</b> — Free every node\</summary>

### Purpose

Deletes all nodes of the tree. It first deletes the left and right subtrees, then deletes the current node. This function is called by the destructor.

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

\</details>

---

\<details>
\<summary>\<b>getHeight(Node\* root)\</b> — Height by recursion\</summary>

### Purpose

Finds the height of a subtree using recursion. An empty tree has height `0`, and a tree with one node has height `1`. It checks all nodes to calculate the height instead of using the stored `height` field.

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

\</details>

---

\<details>
\<summary>\<b>minNode(Node\* temp)\</b> — Leftmost node\</summary>

### Purpose

Moves to the left until it finds a node with no left child. This node contains the smallest value in the BST.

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

\</details>

---

\<details>
\<summary>\<b>maxNode(Node\* temp)\</b> — Rightmost node\</summary>

### Purpose

Moves to the right until it finds a node with no right child. This node contains the largest value in the BST.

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

\</details>

---

\<details>
\<summary>\<b>calculateHeight(Node\* temp)\</b> — Store a node's height\</summary>

### Purpose

Calculates the height of the given node and stores it in `temp->height`. It gets the height of both subtrees using `getHeight()` and adds `1`. No other function currently calls this helper.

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

- Time: `O(n)` (because `getHeight()` checks the subtrees)
- Space: `O(h)` recursion stack

\</details>

---

\<details>
\<summary>\<b>printAtLevel(Node\* root, int level)\</b> — Print one level\</summary>

### Purpose

Prints all nodes at the given level. The root is counted as level `1`. This function is used by `levelorderUsingHeight()` to print the tree level by level.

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

\</details>

---

# 3. Constructor and Destructor

\<details>
\<summary>\<b>BST()\</b> — Default constructor\</summary>

### Purpose

Creates an empty BST by setting `root` to `NULL`.

### Code

```cpp
BST()
{
    root = NULL;
}
```

\</details>

---

\<details>
\<summary>\<b>\~BST()\</b> — Destructor\</summary>

### Purpose

Deletes all nodes by calling `clear(root)`. After deleting the tree, it sets `root` to `NULL`. This helps prevent memory leaks.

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

\</details>

---

# 4. Insertion

\<details> \<summary>\<b>add(Node\* temp, int data)\</b> — Recursive insert\</summary>

### Purpose

Checks the current node and decides where the new value should go. If the value is smaller, it moves left. If it is larger, it moves right. When it finds an empty position (`NULL`), it creates a new node there. If the value already exists, nothing happens.

Each recursive call returns the updated subtree, which is connected back to its parent.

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

\</details>

---

\<details> \<summary>\<b>insert(int data)\</b> — Public insertion\</summary>

### Purpose

Starts the insertion process from `root` by calling `add()`. It also updates `root` with the returned node in case the tree was empty.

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

\</details>

---

# 5. Searching

\<details> \<summary>\<b>search(Node\* temp, int data) const\</b> — Recursive search\</summary>

### Purpose

Searches for the given value in the tree. If the current node contains the value, it returns that node. If the value is smaller, it searches the left subtree. Otherwise, it searches the right subtree. If the value does not exist, it returns `NULL`.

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

\</details>

---

\<details> \<summary>\<b>search(int key)\</b> — Public search\</summary>

### Purpose

Calls the recursive `search()` function starting from `root` and returns the found node. If the value is not found, it returns `NULL`.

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

\</details>

---

\<details> \<summary>\<b>getMin() / getMax()\</b> — Smallest and largest value\</summary>

### Purpose

`getMin()` finds the leftmost node and returns its value.

`getMax()` finds the rightmost node and returns its value.

Both functions use `minNode()` and `maxNode()` to find the required node.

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

Both functions assume that the tree is not empty. If `root` is `NULL`, they try to access `data` through a `NULL` pointer, which causes undefined behaviour.

\</details>

---

# 6. Deletion

The recursive `remove()` first finds the node and then handles three main cases:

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

\<details> \<summary>\<b>remove(Node\* temp, int key)\</b> — Recursive delete\</summary>

### Purpose

Searches for the given value and deletes its node.

There are three main cases:

- **Leaf node:** If the node has no children, delete it and return `NULL`.
- **One child:** If the node has only one child, delete it and return its child so the parent can connect to it.
- **Two children:** If the node has both children, find the smallest node in its right subtree (in-order successor). Copy its value into the current node, then delete the original successor node.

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
            Node* successor = minNode(temp->right);  // The smallest value in the right subtree is the successor.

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

After copying the successor's value, the function continues to check the `key` again. Since the current node now contains the successor's value, it may make one extra recursive call on the left side. This call does not change anything, but it does a little extra work.

### Complexity

- Time: `O(h)` — `O(log n)` on average, `O(n)` worst case
- Space: `O(h)` recursion stack

\</details>

---

\<details> \<summary>\<b>remove(int key)\</b> — Public deletion\</summary>

### Purpose

Starts the deletion process from `root` by calling the recursive `remove()`. It updates `root` with the returned node because the root itself may also be deleted.

If the given value does not exist, the tree remains unchanged.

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

\</details>

---

# 7. Update

\<details> \<summary>\<b>update(Node\* temp, int oldVal, int newVal)\</b> — Recursive update\</summary>

### Purpose

Searches for `oldVal` in the tree. When it finds the node, it directly replaces its value with `newVal`. If the old value does not exist, nothing happens.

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

This function changes the value directly without deleting and inserting the node again. If `newVal` does not follow the BST ordering rule, the tree structure becomes incorrect.

For a safe update, first remove the old value and then insert the new value using `remove(oldVal)` and `insert(newVal)`.

### Complexity

- Time: `O(h)`
- Space: `O(h)` recursion stack

\</details>

---

\<details> \<summary>\<b>update(int oldVal, int newVal)\</b> — Public update\</summary>

### Purpose

Calls the recursive `update()` function starting from `root` to change the old value into the new value.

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

\</details>

---

# 8. Depth-First Traversals

All three traversals visit every node exactly once. The only difference is the order in which they visit and print the nodes.

```text
        [2]
       /   \
     [1]   [3]

Inorder   (Left, Root, Right) → 1 2 3   (sorted order)
Preorder  (Root, Left, Right) → 2 1 3
Postorder (Left, Right, Root) → 1 3 2
```

\<details> \<summary>\<b>inorder(Node\* temp)\</b> — Left, Root, Right\</summary>

### Purpose

First visits the left subtree, then prints the current node, and finally visits the right subtree. In a BST, this traversal prints all values in **ascending order**.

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

\</details>

---

\<details> \<summary>\<b>preorder(Node\* temp)\</b> — Root, Left, Right\</summary>

### Purpose

First prints the current node, then visits the left subtree and finally the right subtree. It is useful when copying a tree because each parent is visited before its children.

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

\</details>

---

\<details> \<summary>\<b>postorder(Node\* temp)\</b> — Left, Right, Root\</summary>

### Purpose

First visits the left and right subtrees, then prints the current node. It is useful when deleting a tree because children are processed before their parent. The `clear()` function also follows this order.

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

\</details>

---

\<details> \<summary>\<b>displayInorder() / displayPreorder() / displayPostorder()\</b> — Public traversals\</summary>

### Purpose

These public functions call their matching traversal functions starting from `root`. Each function prints the tree using a different traversal order.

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

\</details>

---

# 9. Level-Order Traversal

Level-order traversal prints the tree level by level. It starts from the root and visits nodes from left to right at each level.

```text
        [2]
       /   \
     [1]   [3]

Level 1: 2
Level 2: 1 3
```

\<details> \<summary>\<b>levelorderUsingQueue()\</b> — Breadth-first search with a queue\</summary>

### Purpose

Uses a queue to print the tree level by level. First, it adds the root to the queue. Then it removes the front node, prints its value, and adds its left and right children to the queue. This process continues until the queue becomes empty.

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

This function does not check whether the tree is empty. If `root` is `NULL`, it adds `NULL` to the queue and then tries to access its data, causing undefined behaviour.

\</details>

---

\<details> \<summary>\<b>levelorderUsingHeight()\</b> — Level by level using height and printAtLevel()\</summary>

### Purpose

First finds the height of the tree using `getHeight()`. Then it calls `printAtLevel()` for each level to print the nodes at that level.

### Code

```cpp
void levelorderUsingHeight()
{
    // First, find the maximum height of the tree using the root.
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

There is an issue in the loop. The `printAtLevel()` function starts counting levels from `1`, but the loop starts from `0`. Because of this, level `0` prints nothing and the last level is skipped.

To fix it, start the loop from `1` and continue while `i <= h`.

\</details>

---

# 10. Complete Function Checklist

| #  | Function                             | Category    |
| -- | ------------------------------------ | ----------- |
| 1  | `Node()`                             | Node        |
| 2  | `clear()`                            | Helper      |
| 3  | `getHeight()`                        | Helper      |
| 4  | `minNode()`                          | Helper      |
| 5  | `maxNode()`                          | Helper      |
| 6  | `calculateHeight()`                  | Helper      |
| 7  | `printAtLevel()`                     | Helper      |
| 8  | `BST()`                              | Constructor |
| 9  | `~BST()`                             | Destructor  |
| 10 | `add()` / `insert()`                 | Insertion   |
| 11 | `search()` (private + public)        | Searching   |
| 12 | `getMin()`                           | Searching   |
| 13 | `getMax()`                           | Searching   |
| 14 | `remove()` (private + public)        | Deletion    |
| 15 | `update()` (private + public)        | Update      |
| 16 | `inorder()` / `displayInorder()`     | Traversal   |
| 17 | `preorder()` / `displayPreorder()`   | Traversal   |
| 18 | `postorder()` / `displayPostorder()` | Traversal   |
| 19 | `levelorderUsingQueue()`             | Level-order |
| 20 | `levelorderUsingHeight()`            | Level-order |

---

# 11. Complexity Cheat Sheet

`h` = height of the tree. For a balanced BST `h ≈ log n`; for a skewed BST `h = n`. A normal BST does **not** balance itself, so its worst-case height can become `n`.

| Operation                                         |      Average | Worst Case |
| ------------------------------------------------- | -----------: | ---------: |
| `insert()`                                        |   `O(log n)` |     `O(n)` |
| `search()`                                        |   `O(log n)` |     `O(n)` |
| `remove()`                                        |   `O(log n)` |     `O(n)` |
| `update()`                                        |   `O(log n)` |     `O(n)` |
| `getMin()` / `getMax()`                           |   `O(log n)` |     `O(n)` |
| `displayInorder()` / `Preorder()` / `Postorder()` |       `O(n)` |     `O(n)` |
| `levelorderUsingQueue()`                          |       `O(n)` |     `O(n)` |
| `levelorderUsingHeight()`                         | `O(n log n)` |    `O(n²)` |
| `getHeight()` / `calculateHeight()`               |       `O(n)` |     `O(n)` |
| Destructor                                        |       `O(n)` |     `O(n)` |

---

# 12. Important Concepts

- In a BST, all values in the left subtree are **smaller**, and all values in the right subtree are **larger** than the current node.
- In-order traversal prints BST values in **sorted order**.
- Duplicate values are ignored by `insert()`.
- Insert, search, and delete take `O(h)` time, not always `O(log n)`. A normal BST does not balance itself. If sorted values are inserted, the tree can become like a linked list with `h = n`.
- When deleting a node with two children, the **in-order successor** is used. It is the smallest value in the right subtree. The in-order predecessor (largest value in the left subtree) can also be used.
- Recursive helper functions return the updated root of a subtree. The returned node is assigned back to the parent's left or right pointer (for example, `temp->left = remove(temp->left, key)`). This keeps the tree connected after deletion.
- The `height` field inside `Node` is not updated by the BST. The `getHeight()` function calculates the height again whenever it is called.
- The self-balancing version of a BST is called an AVL tree (see `Trees/AVL`).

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
