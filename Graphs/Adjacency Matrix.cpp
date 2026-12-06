#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
	int noOfVertices;
	vector<vector<int>> matrix;
	bool isDirected;

	bool checkValid(int u, int v) const
	{
		if (u < 0 || u >= noOfVertices || v < 0 || v >= noOfVertices)
		{
			return false;
		}
		return true;
	}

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

public:
	Graph(int no, bool directed)
	{
		noOfVertices = (no > 0) ? no : 0;
		isDirected = directed;
		matrix.resize(noOfVertices, vector<int>(noOfVertices, 0));
	}

	// vector<vector<int>> apni memory khud manage aur free karta ha
	~Graph()
	{
	}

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

	bool hasEdge(int u, int v) const
	{
		if (!checkValid(u, v))
		{
			return false;
		}
		return matrix[u][v] != 0;
	}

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
};
