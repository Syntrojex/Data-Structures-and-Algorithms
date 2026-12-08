#include <iostream>
#include <list>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
	int noOfVertices;
	vector<list<pair<int, int>>> adj;   // pair: first = neighbor, second = weight
	bool isDirected;

	bool checkValid(int u, int v)
	{
		return u >= 0 && u < noOfVertices && v >= 0 && v < noOfVertices;
	}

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

	// u ki list se wo sab edges hata deta hai jinka neighbor v ho
	void deleteEdge(int u, int v)
	{
		adj[u].remove_if([v](pair<int, int> e)
		{
			return e.first == v;
		});
	}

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

public:
	Graph(int no, bool directed)
	{
		noOfVertices = (no > 0) ? no : 0;
		isDirected = directed;
		adj.resize(noOfVertices);
	}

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

	int getDegree(int u)
	{
		if (u < 0 || u >= noOfVertices)
		{
			return INT_MAX;
		}

		return adj[u].size();
	}

	int getOutdegree(int u)
	{
		return getDegree(u);
	}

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
};
