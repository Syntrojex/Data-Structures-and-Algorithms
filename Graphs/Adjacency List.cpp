#include <iostream>
#include <list>
#include <vector>
#include <queue>
using namespace std;

class Graph {
	int noOfVertices;
	vector<list<int>> list;
	bool isDirected;

	bool checkValid(int u, int v)
	{
		return u >= 0 && u < noOfVertices && v >= 0 && v < noOfVertices;
	}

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

public:
	Graph(int no, bool directed)
	{
		noOfVertices = (no > 0) ? no : 0;
		isDirected = directed;
		list.resize(noOfVertices);
	}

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

	int getDegree(int u)
	{
		if (u < 0 || u >= noOfVertices)
		{
			return -1;
		}

		return list[u].size();
	}

	int getOutdegree(int u)
	{
		return getDegree(u);
	}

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
