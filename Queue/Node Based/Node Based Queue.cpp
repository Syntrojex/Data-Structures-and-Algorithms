#include <iostream>
using namespace std;

class Node {
public:
	int data;
	Node* next;

	Node(int d)
	{
		data = d;
		next = nullptr;
	}
};

class Queue {
	Node* frontNode;
	Node* rearNode;
	int count;

public:
	Queue()
	{
		frontNode = nullptr;
		rearNode = nullptr;
		count = 0;
	}

	~Queue()
	{
		while (!empty())
		{
			dequeue();
		}
	}

	// Rear par add karna
	void enqueue(int data)
	{
		Node* newNode = new Node(data);

		if (empty())
		{
			frontNode = newNode;
			rearNode = newNode;
		}
		else
		{
			rearNode->next = newNode;
			rearNode = newNode;
		}
		count++;
	}

	// Front se element nikalna
	void dequeue()
	{
		if (empty())
		{
			cout << "Queue Underflow!" << endl;
			return;
		}

		Node* temp = frontNode;
		frontNode = frontNode->next;
		delete temp;
		count--;

		// agar queue khali ho gayi to rear bhi null kar do
		if (frontNode == nullptr)
		{
			rearNode = nullptr;
		}
	}

	int front()
	{
		if (empty())
		{
			cout << "Queue is empty!" << endl;
			return -1;
		}
		return frontNode->data;
	}

	int rear()
	{
		if (empty())
		{
			cout << "Queue is empty!" << endl;
			return -1;
		}
		return rearNode->data;
	}

	bool empty()
	{
		return count == 0;
	}

	int size()
	{
		return count;
	}

	void display()
	{
		Node* curr = frontNode;
		while (curr != nullptr)
		{
			cout << curr->data << " ";
			curr = curr->next;
		}
		cout << endl;
	}

	bool search(int key)
	{
		Node* curr = frontNode;
		while (curr != nullptr)
		{
			if (curr->data == key)
			{
				return true;
			}
			curr = curr->next;
		}
		return false;
	}
};

int main()
{
	Queue q;

	q.enqueue(10);
	q.enqueue(20);
	q.enqueue(30);
	q.display();                    // 10 20 30

	cout << q.front() << endl;      // 10
	cout << q.rear() << endl;       // 30

	q.dequeue();
	q.display();                    // 20 30

	cout << q.search(30) << endl;   // 1
	cout << q.search(10) << endl;   // 0

	return 0;
}
