

\<h1 align="center">Graphs\</h1>

This document contains three C++ graph implementations: **Adjacency List**, **Adjacency Matrix**, and **Weighted Adjacency List**. All three can create directed and undirected graphs. They also support BFS, DFS, path checking, degree checking, and cycle detection.

## 📌 Overview

A graph contains **vertices** (nodes) connected by **edges**. In these three implementations, vertices are numbered from `0` to `V-1`. The constructor decides whether the graph is directed or undirected.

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

| Term       | Meaning                                              |
| ---------- | ---------------------------------------------------- |
| `V`        | number of vertices (`noOfVertices`)                  |
| `E`        | number of edges                                      |
| `deg(u)`   | number of neighbours stored for vertex `u`           |
| Directed   | an edge `u → v` does **not** imply `v → u`           |
| Undirected | `addEdge(u, v)` also stores the reverse edge `v → u` |

All three classes provide these public functions:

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

The traversal and cycle-checking functions work in the same way in all three graph types. The main difference is how each one finds a vertex's neighbours: it reads a list or scans a row in the matrix.

\<details>
\<summary>\<b>BFS\</b> — Breadth-First Search\</summary>
\<br>

BFS starts at one vertex. It visits that vertex first, then its neighbours, then the neighbours of those vertices. It uses a `queue` to visit vertices level by level. A `visited` array makes sure each vertex is visited only once.

```text
Graph: 0-1, 0-2, 1-3, 2-3        BFS(0)

queue: [0]            print 0
queue: [1, 2]         print 1   (push unvisited neighbours of 0)
queue: [2, 3]         print 2
queue: [3]            print 3
Output: 0 1 2 3
```

\</details>

---

\<details>
\<summary>\<b>DFS\</b> — Depth-First Search\</summary>
\<br>

DFS follows one path as far as it can. When it cannot go further, it goes back and tries another path. It uses recursion through the `dfs()` helper. The public `DFS(start)` creates the `visited` array and prints a new line at the end.

```text
Graph: 0-1, 0-2, 1-3, 2-3        DFS(0)

0 → 1 → 3 → (back) → 2
Output: 0 1 3 2
```

\</details>

---

\<details> \<summary>\<b>Cycle detection (directed)\</b> — three-state DFS\</summary> \<br>

Each vertex has one of three states: `0` means not visited, `1` means currently being explored, and `2` means fully processed. If DFS reaches a vertex with state `1`, it has found a back edge. This means the graph has a cycle.

```text
0 → 1 → 2 → 0      state[0] = 1 while exploring 2, then edge 2→0 sees state 1 → cycle
```

\</details>

---

\<details>
\<summary>\<b>Cycle detection (undirected)\</b> — DFS with parent\</summary>
\<br>

In an undirected graph, every edge is stored in both directions. DFS must ignore the edge that goes back to the **parent**. If it finds another already-visited vertex that is not the parent, a cycle exists. The first call uses a fake parent value (`-1`, or `INT_MAX` in the weighted-list version).

```text
0 - 1 - 2 - 0      DFS 0 → 1 → 2, then 2 sees 0 (visited, not parent 1) → cycle
```

\</details>

---

\<details>
\<summary>\<b>isConnected(u, v)\</b> — Is there a path from u to v?\</summary>
\<br>

Runs BFS from `u`. It returns `true` when it reaches `v`. In a directed graph, it follows the direction of the edges.

\</details>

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

- `list[u]` → an STL `list` that stores all neighbours of vertex `u`
- This graph is unweighted, so it stores only neighbour numbers.

```text
Undirected: addEdge(0,1), addEdge(0,2), addEdge(1,2)

0 : 1 → 2
1 : 0 → 2
2 : 0 → 1
```

**Note:** The class member is also named `list`. This name hides the STL type name `list` inside the class after the member is declared. It works here, but using another name such as `adj` is safer.

\<details>
\<summary>\<b>checkValid(u, v)\</b> — Validate vertex numbers\</summary>

### Purpose

Returns `true` only when both `u` and `v` are valid vertex numbers, from `0` to `noOfVertices-1`. Public functions check this before doing their work.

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

\</details>

---

\<details>
\<summary>\<b>Graph(int no, bool directed)\</b> — Constructor\</summary>

### Purpose

Stores the number of vertices. If the given number is zero or negative, it uses `0`. It also stores the graph type and creates one empty list for each vertex.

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

\</details>

---

\<details>
\<summary>\<b>addEdge(u, v)\</b> — Add an edge\</summary>

### Purpose

Adds `v` to the neighbour list of `u`. If the graph is undirected, it also adds `u` to the list of `v`. It does not check for duplicates, so adding the same edge again stores another copy.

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

\</details>

---

\<details>
\<summary>\<b>removeEdge(u, v)\</b> — Remove an edge\</summary>

### Purpose

`list::remove(v)` removes every copy of `v` from the list of `u`. For an undirected graph, it also removes `u` from the list of `v`.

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

\</details>

---

\<details>
\<summary>\<b>hasEdge(u, v)\</b> — Check whether an edge exists\</summary>

### Purpose

Checks every neighbour in `u`'s list to see if `v` is there.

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

\</details>

---

\<details>
\<summary>\<b>getDegree(u)\</b> — Number of neighbours\</summary>

### Purpose

Returns the number of items in `u`'s list. It returns `-1` if `u` is not a valid vertex. In a directed graph, this value is the out-degree.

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

\</details>

---

\<details>
\<summary>\<b>getOutdegree(u)\</b> — Edges leaving u\</summary>

### Purpose

It returns the same result as `getDegree(u)`.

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

\</details>

---

\<details>
\<summary>\<b>getIndegree(u)\</b> — Edges entering u\</summary>

### Purpose

The list stores edges going out from each vertex. To count edges coming into `u`, the function must check every vertex's list.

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

\</details>

---

\<details>
\<summary>\<b>isConnected(u, v)\</b> — Path exists from u to v\</summary>

### Purpose

Runs BFS from `u` and returns `true` if it finds `v`.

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

\</details>

---

\<details>
\<summary>\<b>BFS(start)\</b> — Breadth-first traversal\</summary>

### Purpose

Prints the vertices in BFS order, starting from `start`. It prints only the vertices that can be reached from the start vertex.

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

\</details>

---

\<details> \<summary>\<b>dfs(curr, visited)\</b> — Recursive DFS helper (private)\</summary>

### Purpose

Marks `curr` as visited, prints it, and then calls itself for each neighbour that has not been visited.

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

\</details>

---

\<details> \<summary>\<b>DFS(start)\</b> — Depth-first traversal\</summary>

### Purpose

Checks whether `start` is valid, creates the `visited` array, and calls `dfs()`.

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

\</details>

---

