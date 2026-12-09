/*
  APPROACH: Max Heap use karta hai
  (Max heap ek aisa tree hai jismein har parent apne dono bachon se bara hota hai, to root sab se bara hota hai.
   Array mein: index i ke bachay 2i+1 aur 2i+2 par hote hain.)
  1. Pehle poore array ko max heap bana lo (heapify bottom se upar ki taraf).
  2. Ab arr[0] sab se bara hai. Usay aakhri element se swap kar do, to bara element apni final jagah par.
  3. Heap ka size 1 kam karo aur root par heapify karo taake heap dobara theek ho jaye.
  4. Ye tab tak dohrao jab tak heap khatam na ho jaye.

  Time: Har case mein O(n log n)   Space: O(1)   Stable: Nahi
*/
void heapify(int arr[], int n, int i)
{
	int largest = i;
	int left = 2 * i + 1;
	int right = 2 * i + 2;

	if (left < n && arr[left] > arr[largest])
	{
		largest = left;
	}
	if (right < n && arr[right] > arr[largest])
	{
		largest = right;
	}

	if (largest != i)
	{
		swap(arr[i], arr[largest]);
		heapify(arr, n, largest);
	}
}

void heapSort(int arr[], int n)
{
	// Step 1: max heap banao
	for (int i = n / 2 - 1; i >= 0; i--)
	{
		heapify(arr, n, i);
	}

	// Step 2: sab se bara element aakhir mein bhejte jao
	for (int i = n - 1; i > 0; i--)
	{
		swap(arr[0], arr[i]);
		heapify(arr, i, 0);
	}
}
