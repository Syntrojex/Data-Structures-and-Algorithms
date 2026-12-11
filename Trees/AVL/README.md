 <h1 align="center">AVL Tree</h1>

A complete **AVL Tree (self-balancing Binary Search Tree) implementation in C++**. It covers insertion and deletion with automatic balancing, all four rotation cases (LL, RR, LR, RL), searching, updating, finding minimum and maximum values, and all four traversals. A separate section explains the standalone balancing functions from `VIP Functions.cpp`.

## 📌 Overview

An AVL tree is a Binary Search Tree that keeps its height balanced. For each node, the **balance factor** `BF = height(left) − height(right)` must be `−1`, `0`, or `+1`. If insertion or deletion makes the BF reach `±2`, the tree becomes unbalanced and fixes itself using one or two rotations.

```text
Balanced AVL tree:                 Not an AVL tree (BF = -2 at 10):

        [20]                              [10]
       /    \                                \
    [10]    [30]                            [20]
                                               \
                                               [30]
```

The tree keeps its height at `O(log n)`. Because of this, search, insertion, and deletion are always `O(log n)`. A normal BST only guarantees `O(h)`, and its height can grow to `O(n)`.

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
        left = NULL;
        right = NULL;
    }
};
```

- `data` → the value stored in the node
- `height` → the height of the subtree that starts at this node. `updateHeight()` keeps it updated.
- `left` / `right` → pointers to the left and right children. They are `NULL` when no child exists.

The tree stores only one private member:

```cpp
Node* root;
```

Each node stores its height. This lets us calculate the balance factor in `O(1)` without visiting the subtrees again.

---

# 2. Balance Factor and Heights

<details>
<summary><b>getHeight()</b> — Height of a node</summary>

### Purpose

Returns the node's stored height. If the node is `NULL`, it returns `0`.

### Code

```cpp
int getHeight(Node* temp)
{
    if (temp == NULL)
    {
        return 0;
    }

    return temp->height;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>updateHeight()</b> — Recompute a node's height</summary>

### Purpose

Updates the node's height using this formula: `1 + max(left child height, right child height)`.

### Code

```cpp
void updateHeight(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    temp->height = max(getHeight(temp->left), getHeight(temp->right)) + 1;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>calculateBF()</b> — Balance factor</summary>

### Purpose

Returns the left subtree's height minus the right subtree's height.

### Code

```cpp
int calculateBF(Node* temp)
{
    if (temp == NULL)
    {
        return 0;
    }

    return getHeight(temp->left) - getHeight(temp->right);
}
```

```text
BF = +2 → left side too heavy   (needs LL or LR fix)
BF = -2 → right side too heavy  (needs RR or RL fix)
BF in {-1, 0, +1} → balanced
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 3. Rotations

<details>
<summary><b>rotateRight(Node* x)</b> — Right rotation</summary>

### Purpose

Moves `x`'s left child `y` to the top of the subtree. `x` becomes the right child of `y`, and `y`'s old right subtree becomes the left child of `x`. First update `x`'s height, then update `y`'s height because `x` is now below `y`.

### Code

```cpp
Node* rotateRight(Node* x)
{
    Node* y = x->left;
    Node* temp = y->right;
    y->right = x;
    x->left = temp;
    updateHeight(x);
    updateHeight(y);
    return y;
}
```

```text
      x                 y
     / \               / \
    y   C    ──►      A   x
   / \                   / \
  A   B                 B   C
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>rotateLeft(Node* x)</b> — Left rotation</summary>

### Purpose

This is the opposite of `rotateRight()`. It moves `x`'s right child `y` to the top of the subtree. `x` becomes the left child of `y`, and `y`'s old left subtree becomes the right child of `x`.

### Code

```cpp
Node* rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;
    y->left = x;
    x->right = temp;
    updateHeight(x);
    updateHeight(y);
    return y;
}
```

```text
    x                     y
   / \                   / \
  A   y      ──►        x   C
     / \               / \
    B   C             A   B
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 4. The Four Imbalance Cases

```text
LL Case (BF = +2, left child BF >= 0)      RR Case (BF = -2, right child BF <= 0)
→ one Right Rotation on z                  → one Left Rotation on z

      z                  y                   z                     y
     /                  / \                   \                   / \
    y        ──►      x   z                    y       ──►       z   x
   /                                             \
  x                                               x


LR Case (BF = +2, left child BF < 0)       RL Case (BF = -2, right child BF > 0)
→ Left Rotation on z->left,                → Right Rotation on z->right,
  then Right Rotation on z                   then Left Rotation on z

     z           z              x               z         z                 x
    /           /              / \               \         \               / \
   y    ──►    x     ──►      y   z               y  ──►    x     ──►      z   y
    \         /                                   /           \
     x       y                                   x             y
```

<details>
<summary><b>balance(Node* temp)</b> — Rebalance a subtree</summary>

### Purpose

This is the main balancing function. It first updates the node's height and then checks its balance factor:

- `BF == -2` (right heavy): if the right child is left heavy (`BF > 0`) it is **RL** → rotate the right child right first; then rotate `temp` left (RR needs only that last step).
- `BF == +2` (left heavy): if the left child is right heavy (`BF < 0`) it is **LR** → rotate the left child left first; then rotate `temp` right (LL needs only that last step).
- Otherwise the node is already balanced and is returned unchanged.

It returns the subtree's new root. The calling function must save this returned node.

### Code

```cpp
Node* balance(Node* temp)
{
    updateHeight(temp);

    // Case-1: Right Side Heavy (Negative BF)
    if (calculateBF(temp) == -2)
    {
        // Agar right child Left Heavy hai
        // toh ye RL Case hai
        // Pehle right child par Right Rotation
        if (calculateBF(temp->right) > 0)
        {
            temp->right = rotateRight(temp->right);
        }

        // Agar right child bhi Right Heavy hai
        // toh inner if nahi chalega
        // Ye RR Case hai aur direct Left Rotation hogi
        return rotateLeft(temp);
    }

    // Case-2: Left Side Heavy (Positive BF)
    if (calculateBF(temp) == 2)
    {
        // Agar left child Right Heavy hai
        // toh ye LR Case hai
        // Pehle left child par Left Rotation
        if (calculateBF(temp->left) < 0)
        {
            temp->left = rotateLeft(temp->left);
        }

        // Agar left child bhi Left Heavy hai
        // toh inner if nahi chalega
        // Ye LL Case hai aur direct Right Rotation hogi
        return rotateRight(temp);
    }

    // Agar BF -2 ya +2 nahi hai
    // toh tree already balanced hai
    return temp;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

# 5. Helper Functions

<details>
<summary><b>minNode(Node* temp)</b> — Leftmost node</summary>

### Purpose

Moves left until it reaches a node with no left child. That node has the smallest value in the subtree.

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

- Time: `O(log n)` (height of an AVL tree)
- Space: `O(1)`

</details>

---
<details>
<summary><b>maxNode(Node* temp)</b> — Rightmost node</summary>

### Purpose

Moves right until it reaches a node with no right child. That node has the largest value in the subtree.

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

- Time: `O(log n)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>clear(Node* temp)</b> — Free every node</summary>

### Purpose

Deletes all nodes in post-order: it deletes the children before deleting their parent. The destructor calls this function.

### Code

```cpp
void clear(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    clear(temp->left);
    clear(temp->right);
    delete temp;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(log n)` recursion stack

</details>

---
# 6. Constructor and Destructor

<details>
<summary><b>AVL()</b> — Default constructor</summary>
<br>

```cpp
AVL()
{
    root = NULL;
}
```

</details>

---

<details>
<summary><b>~AVL()</b> — Destructor</summary>

### Purpose

Deletes all nodes by calling `clear(root)`, then sets `root` to `NULL`.

### Code

```cpp
~AVL()
{
    clear(root);
    root = NULL;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(log n)` recursion stack

</details>

---

# 7. Insertion

<details>
<summary><b>add(Node* root, int data)</b> — Recursive insert with rebalancing</summary>

### Purpose

Inserts the value like a normal BST: smaller values go left, larger values go right, and duplicate values are ignored. Then it calls `balance()` on each node while the recursion returns. This fixes any imbalance caused by the new node. Each insertion needs at most one rotation case, either a single or double rotation.

### Code

```cpp
Node* add(Node* root, int data)
{
    if (root == NULL)
    {
        return new Node(data);
    }

    if (root->data > data)
    {
        root->left = add(root->left, data);
    }

    else if (root->data < data)
    {
        root->right = add(root->right, data);
    }

    return balance(root);
}
```

```text
Insert 10, 20, 30 (a straight line to the right = RR case):

 [10]                 [10]                     [20]
                         \                    /    \
                         [20]      ──►     [10]    [30]
                            \            (rotateLeft at 10)
                            [30]
```

### Complexity

- Time: `O(log n)`
- Space: `O(log n)` recursion stack

</details>

---
<details>
<summary><b>insert(int data)</b> — Public insertion</summary>

### Purpose

This public function starts the recursive insertion from `root` and saves the returned root. The root may change after balancing.

### Code

```cpp
void insert(int data)
{
    root = add(root, data);
}
```

### Complexity

- Time: `O(log n)` (guaranteed)
- Space: `O(log n)` recursion stack

</details>

---

# 8. Deletion

<details>
<summary><b>remove(Node* temp, int data)</b> — Recursive delete with rebalancing</summary>

### Purpose

Finds the node using the normal BST search rules. When the node is found, it handles one of four cases: **leaf**, **only left child**, **only right child** (the child takes its place), or **two children** (copy the inorder successor—the smallest node in the right subtree—then delete that successor). As the recursive calls return, `balance()` checks each ancestor on the path.

### Code

```cpp
Node* remove(Node* temp, int data)
{
    if (temp == NULL)
    {
        return NULL;
    }

    if (data < temp->data)
    {
        temp->left = remove(temp->left, data);
    }
    else if (data > temp->data)
    {
        temp->right = remove(temp->right, data);
    }

    else
    {
        // Case-1: Lead Node
        if (temp->left == NULL && temp->right == NULL)
        {
            delete temp;
            return NULL;
        }

        // Case-2: Left Child
        if (temp->left != NULL && temp->right == NULL)
        {
            Node* temp1 = temp->left;
            delete temp;
            return temp1;
        }

        // Case-3: Right Child
        if (temp->left == NULL && temp->right != NULL)
        {
            Node* temp1 = temp->right;
            delete temp;
            return temp1;
        }

        // Case-4: Both Childs
        if (temp->left != NULL && temp->right != NULL)
        {
            Node* successor = minNode(temp->right);
            temp->data = successor->data;

            temp->right = remove(temp->right, successor->data);
        }
    }

    return balance(temp);
}
```

### Note

Unlike insertion, deletion may need rotations at **several** ancestors on the path back to the root. `balance()` checks each of these nodes. The path has only `O(log n)` nodes, so the total time remains `O(log n)`. For a leaf or one-child case, the function returns immediately, and the ancestors above it are balanced as recursion returns.

### Complexity

- Time: `O(log n)`
- Space: `O(log n)` recursion stack

</details>

---
<details>
<summary><b>remove(int data)</b> — Public deletion</summary>

### Purpose

This public function calls the recursive `remove()` and saves the returned root.

### Code

```cpp
void remove(int data)
{
    root = remove(root, data);
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(log n)` recursion stack

</details>

---

# 9. Searching

<details>
<summary><b>search(Node* temp, int data)</b> — Recursive search</summary>

### Purpose

Returns the node that contains `data`. If the value is not found, it returns `NULL`. Since the AVL tree height is `O(log n)`, searching takes logarithmic time.

### Code

```cpp
Node* search(Node* temp, int data)
{
    if (temp == NULL || temp->data == data)
    {
        return temp;
    }

    if (temp->data > data)
    {
        return search(temp->left, data);
    }

    else if (temp->data < data)
    {
        return search(temp->right, data);
    }
}
```

### Note

The last `else if` does not have a final `else`. Because of this, the compiler may show a warning that some paths do not return a value. In practice, that path is not reached because the earlier conditions cover all possible comparisons.

### Complexity

- Time: `O(log n)`
- Space: `O(log n)` recursion stack

</details>

---
<details>
<summary><b>search(int data)</b> — Public search</summary>

### Purpose

This public function starts the search from `root`.

### Code

```cpp
Node* search(int data)
{
    return search(root, data);
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(log n)` recursion stack

</details>

---

<details>
<summary><b>findMin() / findMax()</b> — Smallest and largest value</summary>

### Purpose

Returns the value stored in the leftmost or rightmost node.

### Code

```cpp
int findMax()
{
    return maxNode(root)->data;
}
```

```cpp
int findMin()
{
    return minNode(root)->data;
}
```

### Complexity

- Time: `O(log n)`
- Space: `O(1)`

### Note

If the tree is empty, `minNode()` or `maxNode()` receives `NULL` and tries to access it. This causes undefined behaviour.

</details>

---

# 10. Update

<details>
<summary><b>update(int oldData, int newData)</b> — Public update</summary>

### Purpose

Changes a value safely. If `oldData` exists, the function **removes** it and **inserts** `newData`. This keeps both the BST order and AVL balance correct. If `oldData` is not found, nothing happens.

### Code

```cpp
void update(int oldData, int newData)
{
    if (search(root, oldData) == NULL)
    {
        return;
    }

    root = remove(root, oldData);
    root = add(root, newData);
}
```

### Complexity

- Time: `O(log n)` (one search, one delete, one insert)
- Space: `O(log n)` recursion stack

</details>

---

<details>
<summary><b>update(Node* temp, int oldData, int newData)</b> — Private in-place update</summary>

### Purpose

This is another recursive update method. It changes the node's value directly and calls `balance()` as recursion returns. The public `update()` function does **not** use this method.

### Code

```cpp
Node* update(Node* temp, int oldData, int newData)
{
    if (temp == NULL)
    {
        return NULL;
    }

    if (temp->data == oldData)
    {
        temp->data = newData;
    }

    if (temp->data > oldData)
    {
        temp->left = update(temp->left, oldData, newData);
    }

    else if (temp->data < oldData)
    {
        temp->right = update(temp->right, oldData, newData);
    }

    return balance(temp);
}
```

### Note

Changing a value directly can break the BST order if `newData` does not belong at that node. Also, after the assignment, the conditions compare with the new `temp->data`. This is why the public `update()` removes the old value and inserts the new one instead.

### Complexity

- Time: `O(log n)`
- Space: `O(log n)` recursion stack

</details>

---
# 11. Traversals

All four traversals visit every node once. The depth-first traversals print `" , "` between values, while level-order uses a space.

```text
        [20]
       /    \
    [10]    [30]

Inorder   (L, Root, R) → 10 , 20 , 30    (sorted)
Preorder  (Root, L, R) → 20 , 10 , 30
Postorder (L, R, Root) → 10 , 30 , 20
Levelorder             → 20 10 30
```

<details>
<summary><b>inOrder() / preOrder() / postOrder()</b> — Depth-first traversals</summary>

### Purpose

These are private recursive traversal functions. `inOrder` visits Left, Root, Right (so values appear in ascending order). `preOrder` visits Root, Left, Right. `postOrder` visits Left, Right, Root.

### Code

```cpp
void inOrder(Node* temp)
{
    if (temp == NULL) return;
    inOrder(temp->left);
    cout << temp->data << " , ";
    inOrder(temp->right);
}
void preOrder(Node* temp)
{
    if (temp == NULL) return;
    cout << temp->data << " , ";
    preOrder(temp->left);
    preOrder(temp->right);
}
void postOrder(Node* temp)
{
    if (temp == NULL) return;
    postOrder(temp->left);
    postOrder(temp->right);
    cout << temp->data << " , ";
}
```

### Complexity

- Time: `O(n)`
- Space: `O(log n)` recursion stack (the height of an AVL tree)

</details>

---
<details>
<summary><b>displayInorder() / displayPreorder() / displayPostorder()</b> — Public traversals</summary>

### Purpose

These public functions call their matching private traversal, starting from `root`.

### Code

```cpp
void displayInorder()
{
    inOrder(root);
}

void displayPreorder()
{
    preOrder(root);
}

void displayPostorder()
{
    postOrder(root);
}
```

### Complexity

- Time: `O(n)`
- Space: `O(log n)` recursion stack

</details>

---

<details>
<summary><b>levelorderTraversal()</b> — Breadth-first with a queue</summary>

### Purpose

Prints the tree one level at a time using a queue. It takes the first node from the queue, prints its value, and adds its left and right children. If the tree is empty, it returns immediately.

### Code

```cpp
void levelorderTraversal()
{
    if (root == NULL)
    {
        return;
    }

    queue<Node*> q;

    q.push(root);

    while (!q.empty())
    {
        Node* current = q.front();
        q.pop();

        cout << current->data << " ";

        if (current->left != NULL)
        {
            q.push(current->left);
        }

        if (current->right != NULL)
        {
            q.push(current->right);
        }
    }
}
```

### Complexity

- Time: `O(n)`
- Space: `O(w)` where `w` is the maximum width of the tree (up to `O(n)`)

</details>

---

# 12. VIP Functions (`VIP Functions.cpp`)

<details>
<summary><b>getHeight(Node* temp)</b></summary>

### Purpose

Returns the stored height of a node (`0` for `NULL`).

### Code

```cpp
int getHeight(Node* temp)
{
    if (temp == NULL)
    {
        return 0;
    }

    return temp->height;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>updateHeight(Node* temp)</b></summary>

### Purpose

Recomputes `height = max(left height, right height) + 1`.

### Code

```cpp
void updateHeight(Node* temp)
{
    if (temp == NULL)
    {
        return;
    }

    temp->height = max(getHeight(temp->left), getHeight(temp->right)) + 1;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>calculateBF(Node* temp)</b></summary>

### Purpose

Balance factor = `height(left) − height(right)`; `NULL` gives `0`.

### Code

```cpp
int calculateBF(Node* temp)
{
    if (temp == NULL)
    {
        return 0;
    }

    return getHeight(temp->left) - getHeight(temp->right);
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>rotateRight(Node* x)</b></summary>

### Purpose

Right rotation: `x->left` becomes the new root of the subtree. It fixes the LL case and is also used in the RL case.

### Code

```cpp
Node* rotateRight(Node* x)
{
    Node* y = x->left;
    Node* temp = y->right;
    y->right = x;
    x->left = temp;
    updateHeight(x);
    updateHeight(y);
    return y;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>rotateLeft(Node* x)</b></summary>

### Purpose

Left rotation: `x->right` becomes the new root of the subtree. It fixes the RR case.

### Code

```cpp
Node* rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;
    y->left = x;
    x->right = temp;
    updateHeight(x);
    updateHeight(y);
    return y;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
<details>
<summary><b>balance(Node* temp)</b></summary>

### Purpose

Updates the height and checks the balance factor. `-2` means RR (one left rotation) or RL (right rotation on the right child, then left rotation). `+2` means LL (one right rotation) or LR (left rotation on the left child, then right rotation). It returns the new subtree root.

### Code

```cpp
Node* balance(Node* temp)
{
    updateHeight(temp);

    // Case-1: Right Side Heavy (Negative BF)
    if (calculateBF(temp) == -2)
    {
        // Agar right child Left Heavy hai
        // toh ye RL Case hai
        // Pehle right child par Right Rotation
        if (calculateBF(temp->right) > 0)
        {
            temp->right = rotateRight(temp->right);
        }

        // Agar right child bhi Right Heavy hai
        // toh inner if nahi chalega
        // Ye RR Case hai aur direct Left Rotation hogi
        return rotateLeft(temp);
    }

    // Case-2: Left Side Heavy (Positive BF)
    if (calculateBF(temp) == 2)
    {
        // Agar left child Right Heavy hai
        // toh ye LR Case hai
        // Pehle left child par Left Rotation
        if (calculateBF(temp->left) < 0)
        {
            temp->left = rotateLeft(temp->left);
        }

        // Agar left child bhi Left Heavy hai
        // toh inner if nahi chalega
        // Ye LL Case hai aur direct Right Rotation hogi
        return rotateRight(temp);
    }

    // Agar BF -2 ya +2 nahi hai
    // toh tree already balanced hai
    return temp;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---
**Quick decision table used by `balance()`:**

| BF of node | BF of the heavy child | Case | Fix |
|---:|---:|---|---|
| `+2` | `>= 0` | LL | `rotateRight(node)` |
| `+2` | `< 0` | LR | `rotateLeft(node->left)`, then `rotateRight(node)` |
| `-2` | `<= 0` | RR | `rotateLeft(node)` |
| `-2` | `> 0` | RL | `rotateRight(node->right)`, then `rotateLeft(node)` |

---

# 13. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `Node()` | Node |
| 2 | `getHeight()` | Balancing |
| 3 | `updateHeight()` | Balancing |
| 4 | `calculateBF()` | Balancing |
| 5 | `rotateRight()` | Rotation |
| 6 | `rotateLeft()` | Rotation |
| 7 | `balance()` | Balancing |
| 8 | `minNode()` | Helper |
| 9 | `maxNode()` | Helper |
| 10 | `clear()` | Helper |
| 11 | `AVL()` | Constructor |
| 12 | `~AVL()` | Destructor |
| 13 | `add()` / `insert()` | Insertion |
| 14 | `remove()` (private + public) | Deletion |
| 15 | `search()` (private + public) | Searching |
| 16 | `findMin()` | Searching |
| 17 | `findMax()` | Searching |
| 18 | `update()` (public, remove + insert) | Update |
| 19 | `update()` (private, in place) | Update |
| 20 | `inOrder()` / `displayInorder()` | Traversal |
| 21 | `preOrder()` / `displayPreorder()` | Traversal |
| 22 | `postOrder()` / `displayPostorder()` | Traversal |
| 23 | `levelorderTraversal()` | Traversal |
| 24 | VIP Functions (`getHeight` … `balance`) | Balancing core |

---

# 14. Complexity Cheat Sheet

An AVL tree always has height `O(log n)`. Because of this, path-based operations take `O(log n)` even in the **worst case**. In a normal BST, these operations take `O(h)`, and `h` can become `n`.

| Operation | Time |
|---|---:|
| `getHeight()` / `updateHeight()` / `calculateBF()` | `O(1)` |
| `rotateLeft()` / `rotateRight()` | `O(1)` |
| `balance()` | `O(1)` |
| `insert()` | `O(log n)` |
| `remove()` | `O(log n)` |
| `search()` | `O(log n)` |
| `update()` (remove + insert) | `O(log n)` |
| `findMin()` / `findMax()` | `O(log n)` |
| `displayInorder()` / `Preorder()` / `Postorder()` | `O(n)` |
| `levelorderTraversal()` | `O(n)` |
| Destructor | `O(n)` |

---

# 15. Important Concepts

- Balance factor `BF = height(left) − height(right)`; an AVL tree allows only `-1, 0, +1`.
- `BF = +2` → **left heavy** (LL or LR); `BF = -2` → **right heavy** (RR or RL).
- **Single rotation** fixes LL and RR; **double rotation** fixes LR and RL.
- Rotations never change the inorder sequence, so the BST property is always preserved.
- Rebalancing is done by calling `balance()` on the way back up the recursion, which is why every recursive helper returns the new subtree root.
- After a rotation, heights are updated bottom-up (the lowered node first, then the new root).
- Insertion needs at most one rotation case; deletion may need a rotation at several ancestors.
- Duplicates are ignored by `insert()`.
- In this code `getHeight(NULL) = 0`, but a freshly created `Node` starts with `height = 0` and is only updated when `balance()` runs on its ancestors. A new leaf therefore reports the same height as `NULL`, which can hide an imbalance of exactly one level (for example inserting `1, 2, 3` in order does not trigger a rotation). Setting `height = 1` in the `Node` constructor makes the heights consistent with the usual definition.

---

# 16. Operation Categories

### Structure
- Node
- Helper Functions (`minNode`, `maxNode`, `clear`)

### Balancing Core
- `getHeight()`, `updateHeight()`, `calculateBF()`
- `rotateRight()`, `rotateLeft()`
- `balance()` (LL, RR, LR, RL)
- VIP Functions (the same core as standalone code)

### Construction & Memory
- Default Constructor
- Destructor

### Modification
- Insertion (`insert`)
- Deletion (`remove`)
- Update (`update`)

### Searching
- `search()`
- `findMin()`
- `findMax()`

### Traversal
- Inorder
- Preorder
- Postorder
- Level-order
