#include <iostream>
#include <list>
#include <vector>
using namespace std;

class HashTable {
	int size;
	int count;
	vector<list<int>> table;

	// key ko index mein badalta hai (negative key ke liye bhi sahi chalta hai)
	int hashFunction(int key)
	{
		return ((key % size) + size) % size;
	}

public:
	HashTable(int s)
	{
		size = (s > 0) ? s : 1;
		count = 0;
		table.resize(size);
	}

	bool search(int key)
	{
		int index = hashFunction(key);

		for (int x : table[index])
		{
			if (x == key)
			{
				return true;
			}
		}
		return false;
	}

	void insert(int key)
	{
		// pehle se maujood ho to dobara insert nahi karte
		if (search(key))
		{
			return;
		}

		int index = hashFunction(key);
		table[index].push_back(key);
		count++;
	}

	void remove(int key)
	{
		if (!search(key))
		{
			return;
		}

		int index = hashFunction(key);
		table[index].remove(key);
		count--;
	}

	int getCount()
	{
		return count;
	}

	bool isEmpty()
	{
		return count == 0;
	}

	void display()
	{
		for (int i = 0; i < size; i++)
		{
			cout << i << " : ";
			for (int x : table[i])
			{
				cout << x << " -> ";
			}
			cout << "NULL" << endl;
		}
	}
};

int main()
{
	HashTable h(5);

	h.insert(10);
	h.insert(15);   // 10 aur 15 dono index 0 par aate hain (collision)
	h.insert(20);
	h.insert(7);
	h.insert(12);

	h.display();

	cout << h.search(15) << endl;   // 1
	h.remove(15);
	cout << h.search(15) << endl;   // 0

	h.display();
	return 0;
}
