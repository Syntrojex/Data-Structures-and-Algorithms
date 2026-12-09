/*
  APPROACH: Divide and Conquer
  1. Ek element ko PIVOT chuno (yahan aakhri element).
  2. PARTITION: Array ko is tarah arrange karo ke pivot se chote elements left mein
     aur pivot se bare elements right mein aa jayen. Pivot apni sahi final jagah par pohanch jata hai.
  3. Left aur right hisson par yehi process recursively dohrao.
  Merge sort ki tarah jorne ka kaam nahi hota, kaam partition mein hi ho jata hai.

  Time: Average O(n log n), Worst O(n^2) (jab pivot hamesha sab se chota/bara aaye, jaise already sorted array)
  Space: O(log n) (recursion stack)   Stable: Nahi
*/
int partitionArray(int arr[], int low, int high)
{
	int pivot = arr[high];
	int i = low - 1;   // i chote elements ke hisse ka aakhri index hai

	for (int j = low; j < high; j++)
	{
		if (arr[j] < pivot)
		{
			i++;
			swap(arr[i], arr[j]);
		}
	}
	swap(arr[i + 1], arr[high]);   // pivot ko uski sahi jagah par rakho
	return i + 1;
}

void quickSort(int arr[], int low, int high)
{
	if (low >= high)
	{
		return;
	}

	int p = partitionArray(arr, low, high);
	quickSort(arr, low, p - 1);
	quickSort(arr, p + 1, high);
}

// Call: quickSort(arr, 0, n - 1);
