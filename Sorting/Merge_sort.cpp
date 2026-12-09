/*
  APPROACH: Divide and Conquer
  1. DIVIDE: Array ko beech (mid) se do hisson mein todo.
  2. CONQUER: Dono hisson ko recursively sort karo (jab tak 1 element na reh jaye, wo already sorted hai).
  3. MERGE: Do sorted hisson ko jod kar ek sorted array banao.
     - Dono hisson ke pehle elements compare karo, jo chota ho wo result mein daalo.
     - Jab ek hissa khatam ho jaye to dusre ke bache hue elements seedhe daal do.

  Time: Har case mein O(n log n)   Space: O(n) (temporary arrays L aur R)   Stable: Haan
*/
void mergeArrays(int arr[], int left, int mid, int right)
{
	int n1 = mid - left + 1;
	int n2 = right - mid;

	int* L = new int[n1];
	int* R = new int[n2];

	for (int i = 0; i < n1; i++)
	{
		L[i] = arr[left + i];
	}
	for (int j = 0; j < n2; j++)
	{
		R[j] = arr[mid + 1 + j];
	}

	int i = 0, j = 0, k = left;
	while (i < n1 && j < n2)
	{
		if (L[i] <= R[j])
		{
			arr[k++] = L[i++];
		}
		else
		{
			arr[k++] = R[j++];
		}
	}
	while (i < n1)
	{
		arr[k++] = L[i++];
	}
	while (j < n2)
	{
		arr[k++] = R[j++];
	}

	delete[] L;
	delete[] R;
}

void mergeSort(int arr[], int left, int right)
{
	if (left >= right)
	{
		return;
	}

	int mid = left + (right - left) / 2;
	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	mergeArrays(arr, left, mid, right);
}

// Call: mergeSort(arr, 0, n - 1);
