<h1 align="center">Graphs</h1>

This folder has **Graph implementations in C++**. They show the three classic ways to store a graph: an **Adjacency List**, an **Adjacency Matrix** and a **Weighted Adjacency List**. All three support directed and undirected graphs, BFS / DFS traversal, connectivity checks, degree queries and cycle detection.

## 📌 Overview

A graph is a set of **vertices** (nodes) joined by **edges**. In all three files, the vertices are numbered `0 … V-1`. You choose the graph type (directed or undirected) once, in the constructor.

```text
Undirected graph              Directed graph

   0 ─── 1                       0 ──→ 1
   │     │                       ↑     │
   │     │                       │     ↓
   3 ─── 2                       3 ←── 2
```

```text
Same graph (0-1, 0-3, 1-2, 2-3), three representations

Adjacency List         Adjacency Matrix        Weighted Adjacency List
0 : 1 3                    0 1 2 3             0 : (1, w) (3, w)
1 : 0 2                0 [ 0 1 0 1 ]           1 : (0, w) (2, w)
2 : 1 3                1 [ 1 0 1 0 ]           2 : (1, w) (3, w)
3 : 0 2                2 [ 0 1 0 1 ]           3 : (0, w) (2, w)
                       3 [ 1 0 1 0 ]
```

| Term | Meaning |
|---|---|
| `V` | number of vertices (`noOfVertices`) |
| `E` | number of edges |
| `deg(u)` | number of neighbours stored for vertex `u` |
| Directed | an edge `u → v` does **not** imply `v → u` |
| Undirected | `addEdge(u, v)` also stores the reverse edge `v → u` |

All three classes have the same public functions:

```cpp
Graph(int no, bool directed);
void addEdge(int u, int v);          // matrix and weighted list also take a weight
void removeEdge(int u, int v);
bool hasEdge(int u, int v);
int  getDegree(int u);
int  getOutdegree(int u);
int  getIndegree(int u);
bool isConnected(int u, int v);
void BFS(int start);
void DFS(int start);
void display();
bool hasCycle();
```

---

# 1. Shared Algorithms (How They Work)

Each representation has its own traversal and cycle-detection functions, but the idea is the same. Only the way of reading a vertex's neighbours changes (loop over a list, or loop over a matrix row).

<details>
<summary><b>BFS</b> — Breadth-First Search</summary>
<br>

Visit the start vertex first. Then visit all its neighbours, then their neighbours, level by level. A `queue` (a first-in, first-out line) holds the vertices that wait for their turn. A `visited` array stops us from visiting a vertex twice.

```text
Graph: 0-1, 0-2, 1-3, 2-3        BFS(0)

queue: [0]            print 0
queue: [1, 2]         print 1   (push unvisited neighbours of 0)
queue: [2, 3]         print 2
queue: [3]            print 3
Output: 0 1 2 3
```

</details>

---

<details>
<summary><b>DFS</b> — Depth-First Search</summary>
<br>

Go as deep as possible along one path. When you cannot go further, step back (backtrack) and try another path. This uses recursion (a function that calls itself) in the `dfs()` helper. The public `DFS(start)` creates the `visited` array and prints a new line at the end.

```text
Graph: 0-1, 0-2, 1-3, 2-3        DFS(0)

0 → 1 → 3 → (back) → 2
Output: 0 1 3 2
```

</details>

---

<details>
<summary><b>Cycle detection (directed)</b> — three-state DFS</summary>
<br>

Every vertex has a state: `0` = not visited, `1` = on the current recursion path, `2` = fully done. If we meet a vertex with state `1`, we have come back to a vertex that is still on the path. This is a **back edge**, so there is a cycle.

```text
0 → 1 → 2 → 0      state[0] = 1 while exploring 2, then edge 2→0 sees state 1 → cycle
```

</details>

---

<details>
<summary><b>Cycle detection (undirected)</b> — DFS with parent</summary>
<br>

An undirected edge goes in both directions. So we must ignore the edge back to the **parent** (the vertex we came from). If DFS reaches a visited vertex that is **not** the parent, a cycle exists. The first call uses a fake parent (`-1`, or `INT_MAX` in the list version).

```text
0 - 1 - 2 - 0      DFS 0 → 1 → 2, then 2 sees 0 (visited, not parent 1) → cycle
```

</details>

---

<details>
<summary><b>isConnected(u, v)</b> — Is there a path from u to v?</summary>
<br>

Run a BFS from `u`. Return `true` as soon as `v` is reached. For a directed graph, the path must **follow the edge direction**.

</details>

---

# 2. Adjacency List (`Adjacency List.cpp`)

## 2.1 Class Structure

```cpp
class Graph {
    int noOfVertices;
    vector<list<int>> list;
    bool isDirected;
};
```

- `list[u]` → an STL `list` that holds every neighbour of `u`
- no weights: only the neighbour number is stored

```text
Undirected: addEdge(0,1), addEdge(0,2), addEdge(1,2)

0 : 1 → 2
1 : 0 → 2
2 : 0 → 1
```

**Note:** the data member is named `list`. After its declaration, this name hides the STL type name `list` inside the class. It works because the class never needs `list<int>` as a type again. But a different member name (for example `adj`) is safer.

<details>
<summary><b>checkValid(u, v)</b> — Validate vertex numbers</summary>

### Purpose

Returns `true` only if both `u` and `v` are between `0` and `noOfVertices-1`. Every public function calls it first.

### Code

```cpp
bool checkValid(int u, int v)
{
    return u >= 0 && u < noOfVertices && v >= 0 && v < noOfVertices;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>Graph(int no, bool directed)</b> — Constructor</summary>

### Purpose

Saves the vertex count (a zero or negative count becomes `0`) and the graph type. Then it creates one empty list for each vertex.

### Code

```cpp
Graph(int no, bool directed)
{
    noOfVertices = (no > 0) ? no : 0;
    isDirected = directed;
    list.resize(noOfVertices);
}
```

### Complexity

- Time: `O(V)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>addEdge(u, v)</b> — Add an edge</summary>

### Purpose

Adds `v` to the end of `u`'s list. For an undirected graph, it also adds `u` to `v`'s list. The code does not check for duplicates. If you call it twice, it stores the same edge twice (a **parallel edge**).

### Code

```cpp
void addEdge(int u, int v)
{
    if (!checkValid(u, v))
    {
        return;
    }

    list[u].push_back(v);

    if (!isDirected)
    {
        list[v].push_back(u);
    }
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>removeEdge(u, v)</b> — Remove an edge</summary>

### Purpose

`list::remove(v)` deletes **every** copy of `v` in `u`'s list (all parallel edges). For undirected graphs, it also removes `u` from `v`'s list.

### Code

```cpp
void removeEdge(int u, int v)
{
    if (!checkValid(u, v))
    {
        return;
    }

    list[u].remove(v);

    if (!isDirected)
    {
        list[v].remove(u);
    }
}
```

### Complexity

- Time: `O(deg(u))` (plus `O(deg(v))` if undirected)
- Space: `O(1)`

</details>

---

<details>
<summary><b>hasEdge(u, v)</b> — Check whether an edge exists</summary>

### Purpose

Looks through `u`'s list for `v`.

### Code

```cpp
bool hasEdge(int u, int v)
{
    if (!checkValid(u, v))
    {
        return false;
    }

    for (int x : list[u])
    {
        if (x == v)
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(deg(u))`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getDegree(u)</b> — Number of neighbours</summary>

### Purpose

Returns the size of `u`'s list, or `-1` if the vertex is invalid. For a directed graph, this is the same as the out-degree.

### Code

```cpp
int getDegree(int u)
{
    if (u < 0 || u >= noOfVertices)
    {
        return -1;
    }

    return list[u].size();
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getOutdegree(u)</b> — Edges leaving u</summary>

### Purpose

Same as `getDegree(u)`.

### Code

```cpp
int getOutdegree(int u)
{
    return getDegree(u);
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getIndegree(u)</b> — Edges entering u</summary>

### Purpose

Each list stores only outgoing edges. So we must scan the list of every vertex and count how many contain `u`.

### Code

```cpp
int getIndegree(int u)
{
    if (u < 0 || u >= noOfVertices)
    {
        return -1;
    }

    int count = 0;
    for (int i = 0; i < noOfVertices; i++)
    {
        for (int v : list[i])
        {
            if (v == u)
            {
                count++;
            }
        }
    }
    return count;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>isConnected(u, v)</b> — Path exists from u to v</summary>

### Purpose

Runs a BFS from `u`. It returns `true` when it finds `v`.

### Code

```cpp
bool isConnected(int u, int v)
{
    if (!checkValid(u, v))
    {
        return false;
    }
    if (u == v)
    {
        return true;
    }

    vector<bool> visited(noOfVertices, false);
    queue<int> q;

    visited[u] = true;
    q.push(u);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        for (int next : list[curr])
        {
            if (!visited[next])
            {
                if (next == v)
                {
                    return true;
                }
                visited[next] = true;
                q.push(next);
            }
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>BFS(start)</b> — Breadth-first traversal</summary>

### Purpose

Prints the vertices in BFS order, starting from `start`. It prints only the vertices that can be reached from `start`.

### Code

```cpp
void BFS(int start)
{
    if (start < 0 || start >= noOfVertices)
    {
        return;
    }

    vector<bool> visited(noOfVertices, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        cout << curr << " ";

        for (int next : list[curr])
        {
            if (!visited[next])
            {
                visited[next] = true;
                q.push(next);
            }
        }
    }
    cout << endl;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>dfs(curr, visited)</b> — Recursive DFS helper (private)</summary>

### Purpose

Marks `curr` as visited and prints it. Then it calls itself for every unvisited neighbour.

### Code

```cpp
void dfs(int curr, vector<bool>& visited)
{
    visited[curr] = true;
    cout << curr << " ";

    for (int next : list[curr])
    {
        if (!visited[next])
        {
            dfs(next, visited);
        }
    }
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)` recursion stack

</details>

---

<details>
<summary><b>DFS(start)</b> — Depth-first traversal</summary>

### Purpose

Checks `start`, creates the `visited` array and calls `dfs()`.

### Code

```cpp
void DFS(int start)
{
    if (start < 0 || start >= noOfVertices)
    {
        return;
    }

    vector<bool> visited(noOfVertices, false);
    dfs(start, visited);
    cout << endl;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>display()</b> — Print the adjacency list</summary>

### Purpose

Prints one line per vertex: `vertex : neighbours...`.

### Code

```cpp
void display()
{
    for (int i = 0; i < noOfVertices; i++)
    {
        cout << i << " : ";
        for (int v : list[i])
        {
            cout << v << " ";
        }
        cout << endl;
    }
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>hasCycleDirectedUtil(u, state)</b> — Directed cycle DFS (private)</summary>

### Purpose

Marks `u` as *on the path* (`1`) and explores its neighbours. When finished, it marks `u` as *done* (`2`).

### Code

```cpp
// 0 = unvisited, 1 = current path mein, 2 = done
bool hasCycleDirectedUtil(int u, vector<int>& state)
{
    state[u] = 1;

    for (int v : list[u])
    {
        if (state[v] == 1)
        {
            return true;
        }
        if (state[v] == 0 && hasCycleDirectedUtil(v, state))
        {
            return true;
        }
    }

    state[u] = 2;
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleDirected()</b> — Directed cycle check (private)</summary>

### Purpose

Starts the DFS from every unvisited vertex. This way, graphs with separate parts are also covered.

### Code

```cpp
bool hasCycleDirected()
{
    vector<int> state(noOfVertices, 0);
    for (int i = 0; i < noOfVertices; i++)
    {
        if (state[i] == 0 && hasCycleDirectedUtil(i, state))
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleUndirectedUtil(u, parent, visited)</b> — Undirected cycle DFS (private)</summary>

### Purpose

Reports a cycle when it meets a visited vertex that is not the parent.

### Code

```cpp
bool hasCycleUndirectedUtil(int u, int parent, vector<bool>& visited)
{
    visited[u] = true;

    for (int v : list[u])
    {
        if (!visited[v])
        {
            if (hasCycleUndirectedUtil(v, u, visited))
            {
                return true;
            }
        }
        else if (v != parent)
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleUndirected()</b> — Undirected cycle check (private)</summary>

### Purpose

Runs the DFS from every unvisited vertex.

### Code

```cpp
bool hasCycleUndirected()
{
    vector<bool> visited(noOfVertices, false);
    for (int i = 0; i < noOfVertices; i++)
    {
        if (!visited[i] && hasCycleUndirectedUtil(i, -1, visited))
        {
            return true;
        }
    }
    return false;
}
```

**Note:** a self-loop `addEdge(2, 2)` stores `2` twice in `2`'s list. The second copy is a visited vertex that is not the parent. So the check returns `true`, which is correct (a self-loop is a cycle).

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycle()</b> — Public cycle check</summary>

### Purpose

Picks the directed or undirected algorithm, based on `isDirected`.

### Code

```cpp
bool hasCycle()
{
    if (isDirected)
    {
        return hasCycleDirected();
    }
    else
    {
        return hasCycleUndirected();
    }
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

# 3. Adjacency Matrix (`Adjacency Matrix.cpp`)

## 3.1 Class Structure

```cpp
class Graph {
    int noOfVertices;
    vector<vector<int>> matrix;
    bool isDirected;
};
```

- `matrix[u][v] != 0` → an edge `u → v` exists. The stored number is its **weight** (the cost of the edge)
- `matrix[u][v] == 0` → no edge
- the default weight is `1`, so graphs without weights use only `0` and `1`

```text
Undirected: addEdge(0,1), addEdge(0,2), addEdge(1,2)

    0 1 2
0 : 0 1 1
1 : 1 0 1
2 : 1 1 0
```

An undirected graph makes a **symmetric** matrix (both sides of the diagonal match: `matrix[u][v] == matrix[v][u]`).

<details>
<summary><b>checkValid(u, v)</b> — Validate vertex numbers</summary>

### Purpose

Returns `false` if either vertex is not between `0` and `noOfVertices-1`.

### Code

```cpp
bool checkValid(int u, int v) const
{
    if (u < 0 || u >= noOfVertices || v < 0 || v >= noOfVertices)
    {
        return false;
    }
    return true;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>Graph(int no, bool directed)</b> — Constructor</summary>

### Purpose

Creates a `V × V` matrix filled with `0`.

### Code

```cpp
Graph(int no, bool directed)
{
    noOfVertices = (no > 0) ? no : 0;
    isDirected = directed;
    matrix.resize(noOfVertices, vector<int>(noOfVertices, 0));
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V²)`

</details>

---

<details>
<summary><b>~Graph()</b> — Destructor</summary>

### Purpose

The body is empty, because `vector<vector<int>>` frees its own memory.

### Code

```cpp
// vector<vector<int>> apni memory khud manage aur free karta ha
~Graph()
{
}
```

### Complexity

- Time: `O(V²)` (vector cleanup)
- Space: `O(1)`

</details>

---

<details>
<summary><b>addEdge(u, v, weight = 1)</b> — Add or update an edge</summary>

### Purpose

Writes `weight` into `matrix[u][v]` (and into `matrix[v][u]` if undirected). If the edge already exists, the new weight **replaces** the old one. So parallel edges are not possible.

### Code

```cpp
void addEdge(int u, int v, int weight = 1)
{
    if (!checkValid(u, v) || weight == 0)
    {
        return;
    }

    matrix[u][v] = weight;

    if (!isDirected)
    {
        matrix[v][u] = weight;
    }
}
```

**Important:** a weight of `0` is rejected (the function just returns), because `0` means *no edge* in this design. Negative weights are allowed.

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>removeEdge(u, v)</b> — Remove an edge</summary>

### Purpose

Sets the cell back to `0`. For an undirected graph, it also sets the mirror cell (`matrix[v][u]`) to `0`.

### Code

```cpp
void removeEdge(int u, int v)
{
    if (!checkValid(u, v))
    {
        return;
    }

    matrix[u][v] = 0;

    if (!isDirected)
    {
        matrix[v][u] = 0;
    }
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>hasEdge(u, v)</b> — Check whether an edge exists</summary>

### Purpose

Only checks `matrix[u][v] != 0`, so the lookup takes constant time (it does not depend on the graph size).

### Code

```cpp
bool hasEdge(int u, int v) const
{
    if (!checkValid(u, v))
    {
        return false;
    }
    return matrix[u][v] != 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getDegree(u)</b> — Number of neighbours</summary>

### Purpose

Counts the cells in row `u` that are not zero. Returns `-1` if the vertex is invalid.

### Code

```cpp
int getDegree(int u) const
{
    if (u < 0 || u >= noOfVertices)
    {
        return -1;
    }

    int count = 0;
    for (int i = 0; i < noOfVertices; i++)
    {
        if (matrix[u][i] != 0)
        {
            count++;
        }
    }
    return count;
}
```

### Complexity

- Time: `O(V)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getOutdegree(u)</b> — Edges leaving u</summary>

### Purpose

Counts the cells in **row** `u` that are not zero (`matrix[u][i]`).

### Code

```cpp
// Out-degree: vertex 'u' se bahar nikalne wali edges (row 'u' fix, column 'i' chalta hai -> matrix[u][i])
// In-degree: vertex 'u' ke andar aane wali edges (row 'i' chalti hai, column 'u' fix -> matrix[i][u])
//   In-degree  = 2 (0->2 aur 1->2 andar aa rahi hain is liye [][2] k sath check kren ge konse 1 hain)
//   Out-degree = 1 (2->3 bahar ja rahi hai)
int getOutdegree(int u) const
{
    if (u < 0 || u >= noOfVertices)
    {
        return -1;
    }

    int count = 0;
    for (int i = 0; i < noOfVertices; i++)
    {
        if (matrix[u][i] != 0)
        {
            count++;
        }
    }
    return count;
}
```

```text
Out-degree: scan the ROW    matrix[u][i]
In-degree:  scan the COLUMN matrix[i][u]
```

### Complexity

- Time: `O(V)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getIndegree(u)</b> — Edges entering u</summary>

### Purpose

Counts the cells in **column** `u` that are not zero (`matrix[i][u]`). This is cheaper than in the list version, because a column has only `V` cells.

### Code

```cpp
int getIndegree(int u) const
{
    if (u < 0 || u >= noOfVertices)
    {
        return -1;
    }

    int count = 0;
    for (int i = 0; i < noOfVertices; i++)
    {
        if (matrix[i][u] != 0)
        {
            count++;
        }
    }
    return count;
}
```

### Complexity

- Time: `O(V)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>isConnected(u, v)</b> — Path exists from u to v</summary>

### Purpose

Runs a BFS from `u`. It finds the neighbours of `curr` by scanning row `curr`.

### Code

```cpp
// Check karta hai ke kya 'u' se 'v' tak koi path maujood hai
bool isConnected(int u, int v) const
{
    if (!checkValid(u, v))
    {
        return false;
    }
    if (u == v)
    {
        return true;
    }

    vector<bool> visited(noOfVertices, false);
    queue<int> q;

    visited[u] = true;
    q.push(u);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        for (int next = 0; next < noOfVertices; next++)
        {
            if (matrix[curr][next] != 0 && !visited[next])
            {
                if (next == v)
                {
                    return true;
                }
                visited[next] = true;
                q.push(next);
            }
        }
    }

    return false;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>BFS(start)</b> — Breadth-first traversal</summary>

### Purpose

Same as the list version, but the neighbour loop goes `for next = 0 … V-1` and checks `matrix[curr][next] != 0`.

### Code

```cpp
void BFS(int start) const
{
    if (start < 0 || start >= noOfVertices)
    {
        return;
    }

    vector<bool> visited(noOfVertices, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        cout << curr << " ";

        for (int next = 0; next < noOfVertices; next++)
        {
            if (matrix[curr][next] != 0 && !visited[next])
            {
                visited[next] = true;
                q.push(next);
            }
        }
    }
    cout << endl;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>dfs(curr, visited)</b> — Recursive DFS helper (private)</summary>

### Purpose

Recursive DFS that reads matrix rows.

### Code

```cpp
void dfs(int curr, vector<bool>& visited) const
{
    visited[curr] = true;
    cout << curr << " ";

    for (int next = 0; next < noOfVertices; next++)
    {
        if (matrix[curr][next] != 0 && !visited[next])
        {
            dfs(next, visited);
        }
    }
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)` recursion stack

</details>

---

<details>
<summary><b>DFS(start)</b> — Depth-first traversal</summary>

### Purpose

Checks `start` and starts the recursive DFS.

### Code

```cpp
void DFS(int start) const
{
    if (start < 0 || start >= noOfVertices)
    {
        return;
    }

    vector<bool> visited(noOfVertices, false);
    dfs(start, visited);
    cout << endl;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>display()</b> — Print the matrix</summary>

### Purpose

Prints a top row of column numbers, then each row with its row number. If the graph has no vertices, it prints `Graph is empty.`

### Code

```cpp
void display() const
{
    if (noOfVertices <= 0)
    {
        cout << "Graph is empty." << endl;
        return;
    }

    // ye loop uper b headings print kar de ga taake parhne mein easy rahe kaam
    cout << "    ";
    for (int j = 0; j < noOfVertices; j++)
    {
        cout << j << " ";
    }
    cout << endl;

    for (int i = 0; i < noOfVertices; i++)
    {
        cout << i << " : ";
        for (int j = 0; j < noOfVertices; j++)
        {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
}
```

**Note:** with 10 or more vertices, the two-digit numbers move the column headings out of line a little.

### Complexity

- Time: `O(V²)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>hasCycleDirectedUtil(u, state)</b> — Directed cycle DFS (private)</summary>

### Purpose

A three-state DFS (`0`, `1`, `2`) that reads matrix rows.

### Code

```cpp
bool hasCycleDirectedUtil(int u, vector<int>& state) const
{
    state[u] = 1;

    for (int v = 0; v < noOfVertices; v++)
    {
        if (matrix[u][v] != 0)
        {
            if (state[v] == 1)
            {
                return true;
            }
            if (state[v] == 0 && hasCycleDirectedUtil(v, state))
            {
                return true;
            }
        }
    }

    state[u] = 2;
    return false;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleDirected()</b> — Directed cycle check (private)</summary>

### Purpose

Starts the DFS from every unvisited vertex.

### Code

```cpp
bool hasCycleDirected() const
{
    vector<int> state(noOfVertices, 0);
    for (int i = 0; i < noOfVertices; i++)
    {
        if (state[i] == 0 && hasCycleDirectedUtil(i, state))
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleUndirectedUtil(u, parent, visited)</b> — Undirected cycle DFS (private)</summary>

### Purpose

A cycle exists if a visited neighbour is not the parent.

### Code

```cpp
bool hasCycleUndirectedUtil(int u, int parent, vector<bool>& visited) const
{
    visited[u] = true;

    for (int v = 0; v < noOfVertices; v++)
    {
        if (matrix[u][v] != 0)
        {
            if (!visited[v])
            {
                if (hasCycleUndirectedUtil(v, u, visited))
                {
                    return true;
                }
            }
            else if (v != parent)
            {
                return true;
            }
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleUndirected()</b> — Undirected cycle check (private)</summary>

### Purpose

Runs the DFS from every unvisited vertex. The starting parent is `-1`.

### Code

```cpp
bool hasCycleUndirected() const
{
    vector<bool> visited(noOfVertices, false);
    for (int i = 0; i < noOfVertices; i++)
    {
        if (!visited[i] && hasCycleUndirectedUtil(i, -1, visited))
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycle()</b> — Public cycle check</summary>

### Purpose

Picks the directed or undirected check.

### Code

```cpp
bool hasCycle() const
{
    if (isDirected)
    {
        return hasCycleDirected();
    }
    else
    {
        return hasCycleUndirected();
    }
}
```

### Complexity

- Time: `O(V²)`
- Space: `O(V)`

</details>

---

# 4. Weighted Adjacency List (`Weighted Adjacency List.cpp`)

## 4.1 Class Structure

```cpp
class Graph {
    int noOfVertices;
    vector<list<pair<int, int>>> adj;   // pair: first = neighbor, second = weight
    bool isDirected;
};
```

- every neighbour is a `pair<int, int>`: `first` = the neighbour vertex, `second` = the **edge weight**
- unlike the matrix version, a weight of `0` (or a negative number) is a valid weight
- the default weight is `1`

```text
addEdge(0, 1, 5), addEdge(0, 2, 3), addEdge(1, 2, 2)   (undirected)

0 : (1, 5) (2, 3)
1 : (0, 5) (2, 2)
2 : (0, 3) (1, 2)
```

If a vertex is invalid or an edge is missing, the query functions return `INT_MAX`. This is why `<climits>` is included.

<details>
<summary><b>checkValid(u, v)</b> — Validate vertex numbers</summary>

### Purpose

Returns `true` only if both vertices are in range.

### Code

```cpp
bool checkValid(int u, int v)
{
    return u >= 0 && u < noOfVertices && v >= 0 && v < noOfVertices;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>Graph(int no, bool directed)</b> — Constructor</summary>

### Purpose

Creates one empty list of pairs for each vertex.

### Code

```cpp
Graph(int no, bool directed)
{
    noOfVertices = (no > 0) ? no : 0;
    isDirected = directed;
    adj.resize(noOfVertices);
}
```

### Complexity

- Time: `O(V)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>setEdge(u, v, weight)</b> — Insert or update one directed entry (private)</summary>

### Purpose

Looks for `v` in `u`'s list. If it finds `v`, it only updates the weight. If not, it adds a new `(v, weight)` pair at the end. This keeps the graph free of duplicate edges.

### Code

```cpp
// u se v ki edge ka weight set karta hai (edge pehle se ho to sirf weight update)
void setEdge(int u, int v, int weight)
{
    for (pair<int, int>& e : adj[u])
    {
        if (e.first == v)
        {
            e.second = weight;
            return;
        }
    }
    adj[u].push_back(make_pair(v, weight));
}
```

### Complexity

- Time: `O(deg(u))`
- Space: `O(1)`

</details>

---

<details>
<summary><b>deleteEdge(u, v)</b> — Remove one directed entry (private)</summary>

### Purpose

Uses `list::remove_if` with a lambda (a small function written inline) `[v](pair<int,int> e){ return e.first == v; }`. It matches any pair whose neighbour is `v`.

### Code

```cpp
// u ki list se wo sab edges hata deta hai jinka neighbor v ho
void deleteEdge(int u, int v)
{
    adj[u].remove_if([v](pair<int, int> e)
    {
        return e.first == v;
    });
}
```

`remove_if` needs the lambda because `list::remove(value)` would compare the whole pair (neighbour **and** weight). We want to compare only the neighbour.

### Complexity

- Time: `O(deg(u))`
- Space: `O(1)`

</details>

---

<details>
<summary><b>addEdge(u, v, weight = 1)</b> — Add or update an edge</summary>

### Purpose

Calls `setEdge(u, v, weight)`. For an undirected graph, it also calls `setEdge(v, u, weight)`.

### Code

```cpp
void addEdge(int u, int v, int weight = 1)
{
    if (!checkValid(u, v))
    {
        return;
    }

    setEdge(u, v, weight);

    if (!isDirected)
    {
        setEdge(v, u, weight);
    }
}
```

### Complexity

- Time: `O(deg(u))` (twice if undirected)
- Space: `O(1)`

</details>

---

<details>
<summary><b>removeEdge(u, v)</b> — Remove an edge</summary>

### Purpose

Calls `deleteEdge` for `u → v`. If the graph is undirected, it also calls it for `v → u`.

### Code

```cpp
void removeEdge(int u, int v)
{
    if (!checkValid(u, v))
    {
        return;
    }

    deleteEdge(u, v);

    if (!isDirected)
    {
        deleteEdge(v, u);
    }
}
```

### Complexity

- Time: `O(deg(u))` (plus `O(deg(v))` if undirected)
- Space: `O(1)`

</details>

---

<details>
<summary><b>hasEdge(u, v)</b> — Check whether an edge exists</summary>

### Purpose

Looks through `u`'s list for a pair whose `first` is `v`.

### Code

```cpp
bool hasEdge(int u, int v)
{
    if (!checkValid(u, v))
    {
        return false;
    }

    for (pair<int, int> e : adj[u])
    {
        if (e.first == v)
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(deg(u))`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getWeight(u, v)</b> — Weight of an edge</summary>

### Purpose

Returns the weight of `u → v`, or `INT_MAX` if the vertices are invalid or the edge does not exist.

### Code

```cpp
// u se v ki edge ka weight deta hai, edge na ho ya vertex galat ho to INT_MAX
int getWeight(int u, int v)
{
    if (!checkValid(u, v))
    {
        return INT_MAX;
    }

    for (pair<int, int> e : adj[u])
    {
        if (e.first == v)
        {
            return e.second;
        }
    }
    return INT_MAX;
}
```

### Complexity

- Time: `O(deg(u))`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getDegree(u)</b> — Number of neighbours</summary>

### Purpose

Returns the size of `u`'s list, or `INT_MAX` if the vertex is invalid.

### Code

```cpp
int getDegree(int u)
{
    if (u < 0 || u >= noOfVertices)
    {
        return INT_MAX;
    }

    return adj[u].size();
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getOutdegree(u)</b> — Edges leaving u</summary>

### Purpose

Same as `getDegree(u)`.

### Code

```cpp
int getOutdegree(int u)
{
    return getDegree(u);
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>getIndegree(u)</b> — Edges entering u</summary>

### Purpose

Scans every list and counts the pairs whose `first` is `u`.

### Code

```cpp
int getIndegree(int u)
{
    if (u < 0 || u >= noOfVertices)
    {
        return INT_MAX;
    }

    int count = 0;
    for (int i = 0; i < noOfVertices; i++)
    {
        for (pair<int, int> e : adj[i])
        {
            if (e.first == u)
            {
                count++;
            }
        }
    }
    return count;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>isConnected(u, v)</b> — Path exists from u to v</summary>

### Purpose

A BFS that ignores the weights.

### Code

```cpp
bool isConnected(int u, int v)
{
    if (!checkValid(u, v))
    {
        return false;
    }
    if (u == v)
    {
        return true;
    }

    vector<bool> visited(noOfVertices, false);
    queue<int> q;

    visited[u] = true;
    q.push(u);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        for (pair<int, int> e : adj[curr])
        {
            int next = e.first;
            if (!visited[next])
            {
                if (next == v)
                {
                    return true;
                }
                visited[next] = true;
                q.push(next);
            }
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>BFS(start)</b> — Breadth-first traversal</summary>

### Purpose

Same BFS as the other versions. It ignores the weights.

### Code

```cpp
void BFS(int start)
{
    if (start < 0 || start >= noOfVertices)
    {
        return;
    }

    vector<bool> visited(noOfVertices, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        cout << curr << " ";

        for (pair<int, int> e : adj[curr])
        {
            if (!visited[e.first])
            {
                visited[e.first] = true;
                q.push(e.first);
            }
        }
    }
    cout << endl;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>dfs(curr, visited)</b> — Recursive DFS helper (private)</summary>

### Purpose

Recursive DFS. It ignores the weights.

### Code

```cpp
void dfs(int curr, vector<bool>& visited)
{
    visited[curr] = true;
    cout << curr << " ";

    for (pair<int, int> e : adj[curr])
    {
        if (!visited[e.first])
        {
            dfs(e.first, visited);
        }
    }
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)` recursion stack

</details>

---

<details>
<summary><b>DFS(start)</b> — Depth-first traversal</summary>

### Purpose

Checks `start` and calls `dfs()`.

### Code

```cpp
void DFS(int start)
{
    if (start < 0 || start >= noOfVertices)
    {
        return;
    }

    vector<bool> visited(noOfVertices, false);
    dfs(start, visited);
    cout << endl;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>display()</b> — Print the weighted list</summary>

### Purpose

Prints `vertex : (neighbor, weight) ...` for every vertex.

### Code

```cpp
// format: vertex : (neighbor, weight) (neighbor, weight) ...
void display()
{
    for (int i = 0; i < noOfVertices; i++)
    {
        cout << i << " : ";
        for (pair<int, int> e : adj[i])
        {
            cout << "(" << e.first << ", " << e.second << ") ";
        }
        cout << endl;
    }
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>hasCycleDirectedUtil(u, state)</b> — Directed cycle DFS (private)</summary>

### Purpose

A three-state DFS that uses `e.first` as the neighbour.

### Code

```cpp
// 0 = unvisited, 1 = current path mein, 2 = done
bool hasCycleDirectedUtil(int u, vector<int>& state)
{
    state[u] = 1;

    for (pair<int, int> e : adj[u])
    {
        int v = e.first;
        if (state[v] == 1)
        {
            return true;
        }
        if (state[v] == 0 && hasCycleDirectedUtil(v, state))
        {
            return true;
        }
    }

    state[u] = 2;
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleDirected()</b> — Directed cycle check (private)</summary>

### Purpose

Starts the DFS from every unvisited vertex.

### Code

```cpp
bool hasCycleDirected()
{
    vector<int> state(noOfVertices, 0);
    for (int i = 0; i < noOfVertices; i++)
    {
        if (state[i] == 0 && hasCycleDirectedUtil(i, state))
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleUndirectedUtil(u, parent, visited)</b> — Undirected cycle DFS (private)</summary>

### Purpose

A cycle exists if a visited neighbour is not the parent.

### Code

```cpp
bool hasCycleUndirectedUtil(int u, int parent, vector<bool>& visited)
{
    visited[u] = true;

    for (pair<int, int> e : adj[u])
    {
        int v = e.first;
        if (!visited[v])
        {
            if (hasCycleUndirectedUtil(v, u, visited))
            {
                return true;
            }
        }
        else if (v != parent)
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycleUndirected()</b> — Undirected cycle check (private)</summary>

### Purpose

Runs the DFS from every unvisited vertex. The starting parent is `INT_MAX`.

### Code

```cpp
bool hasCycleUndirected()
{
    vector<bool> visited(noOfVertices, false);
    for (int i = 0; i < noOfVertices; i++)
    {
        if (!visited[i] && hasCycleUndirectedUtil(i, INT_MAX, visited))
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

<details>
<summary><b>hasCycle()</b> — Public cycle check</summary>

### Purpose

Picks the directed or undirected check.

### Code

```cpp
bool hasCycle()
{
    if (isDirected)
    {
        return hasCycleDirected();
    }
    else
    {
        return hasCycleUndirected();
    }
}
```

### Complexity

- Time: `O(V + E)`
- Space: `O(V)`

</details>

---

# 5. Complete Function Checklist

### Construction
- `Graph(int no, bool directed)`
- `~Graph()` *(matrix only, empty)*

### Edge Operations
- `addEdge()`
- `removeEdge()`
- `hasEdge()`
- `getWeight()` *(weighted list only)*
- `setEdge()`, `deleteEdge()` *(weighted list, private helpers)*

### Degree
- `getDegree()`
- `getOutdegree()`
- `getIndegree()`

### Traversal and Connectivity
- `BFS()`
- `DFS()` with `dfs()`
- `isConnected()`

### Cycle Detection
- `hasCycle()`
- `hasCycleDirected()` with `hasCycleDirectedUtil()`
- `hasCycleUndirected()` with `hasCycleUndirectedUtil()`

### Utility
- `checkValid()`
- `display()`

---

# 6. Complexity Cheat Sheet

| Operation | Adjacency List | Adjacency Matrix | Weighted Adjacency List |
|---|---|---|---|
| Storage | `O(V + E)` | `O(V²)` | `O(V + E)` |
| `addEdge` | `O(1)` | `O(1)` | `O(deg(u))` |
| `removeEdge` | `O(deg(u))` | `O(1)` | `O(deg(u))` |
| `hasEdge` | `O(deg(u))` | `O(1)` | `O(deg(u))` |
| `getWeight` | - | `O(1)` (read cell) | `O(deg(u))` |
| `getDegree` / `getOutdegree` | `O(1)` | `O(V)` | `O(1)` |
| `getIndegree` | `O(V + E)` | `O(V)` | `O(V + E)` |
| `BFS` / `DFS` | `O(V + E)` | `O(V²)` | `O(V + E)` |
| `isConnected` | `O(V + E)` | `O(V²)` | `O(V + E)` |
| `hasCycle` | `O(V + E)` | `O(V²)` | `O(V + E)` |
| `display` | `O(V + E)` | `O(V²)` | `O(V + E)` |

BFS, DFS and cycle detection use `O(V)` extra space in all three (for the visited array, the queue or the recursion stack).

---

# 7. Which Representation to Use?

| Point | Adjacency List | Adjacency Matrix | Weighted Adjacency List |
|---|---|---|---|
| Best for | Sparse graphs | Dense graphs, fast edge lookup | Sparse graphs with weights |
| Edge lookup | Slow (scan list) | Instant | Slow (scan list) |
| Memory | Small | Large (`V²` cells) | Small |
| Weights | Not stored | Stored in the cell (`0` = no edge) | Stored in the pair (`0` allowed) |
| Parallel edges | Allowed (duplicates stored) | Impossible (cell overwritten) | Impossible (weight updated) |
| Invalid-input result | `-1` | `-1` | `INT_MAX` |
| Iterate neighbours | `O(deg)` | `O(V)` | `O(deg)` |

---

# 8. Important Concepts

- **Directed vs undirected:** an undirected `addEdge` stores two entries (`u→v` and `v→u`). A directed one stores one.
- **Degree:** in an undirected graph, `getDegree` gives the number of neighbours. In a directed graph, `getDegree` in this code gives the **out-degree**. The total degree is `getIndegree + getOutdegree`.
- **In-degree is slow in lists:** the lists store each edge under its source vertex. To count incoming edges, you must scan everything.
- **`visited` array:** stops BFS and DFS from going around a cycle forever.
- **Disconnected graphs:** `BFS(start)` and `DFS(start)` only reach the vertices connected to `start`. The cycle checks loop over all vertices, so they cover every separate part (component).
- **Directed vs undirected cycle detection:** directed graphs need the three-state idea (*on current path*). Undirected graphs only need to ignore the parent.
- **Weights are ignored by traversal:** BFS finds paths with the fewest **edges**, not the lowest total weight. To find the shortest weighted path, you need Dijkstra's algorithm. This folder does not include it.
- **Recursion depth:** `dfs()` is recursive, so a very long path can use a lot of stack memory.

---

# 9. Operation Categories

### Storage
- Adjacency List (`vector<list<int>>`)
- Adjacency Matrix (`vector<vector<int>>`)
- Weighted Adjacency List (`vector<list<pair<int,int>>>`)

### Modification
- `addEdge()`
- `removeEdge()`

### Query
- `hasEdge()`
- `getWeight()`
- `getDegree()`, `getOutdegree()`, `getIndegree()`
- `isConnected()`

### Traversal
- `BFS()`
- `DFS()`

### Analysis
- `hasCycle()`

### Display
- `display()`
