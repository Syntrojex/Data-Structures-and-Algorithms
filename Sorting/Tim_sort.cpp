/*
  APPROACH: Insertion sort + Merge sort ka combination (Hybrid)
  Idea ye hai ke insertion sort chhote arrays par tez hota hai, aur merge sort bare arrays par.
  1. Array ko chhote tukron (RUN) mein baanto aur har tukre ko insertion sort se sort karo.
  2. Phir sorted tukron ko merge sort ki tarah jodo: pehle size RUN ke do tukre, phir 2*RUN ke, phir 4*RUN ke...
     jab tak poora array ek ho jaye.

  Note: Ye simplified version hai. Asli Tim sort pehle se maujood sorted hisse (natural runs) dhoondta hai
  aur galloping mode jaisi extra cheezein use karta hai. Python aur Java isi ka advanced version use karte hain.

  Time: Worst O(n log n), Best O(n)   Space: O(n)   Stable: Haan
*/
const int RUN = 4;   // asli mein 32 ya 64 hota hai, yahan chhota rakha taake chhote array par bhi merge chale

void insertionSortRange(int arr[], int left, int right)
{
	for (int i = left + 1; i <= right; i++)
	{
		int key = arr[i];
		int j = i - 1;

		while (j >= left && arr[j] > key)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
	}
}

// do sorted hisson (left..mid aur mid+1..right) ko jorta hai (Merge sort wala hi function)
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

void timSort(int arr[], int n)
{
	// Step 1: har RUN size ke tukre ko insertion sort karo
	for (int i = 0; i < n; i += RUN)
	{
		int right = (i + RUN - 1 < n - 1) ? (i + RUN - 1) : (n - 1);
		insertionSortRange(arr, i, right);
	}

	// Step 2: tukron ko merge karte jao (size har baar double)
	for (int size = RUN; size < n; size *= 2)
	{
		for (int left = 0; left < n; left += 2 * size)
		{
			int mid = left + size - 1;
			int right = (left + 2 * size - 1 < n - 1) ? (left + 2 * size - 1) : (n - 1);

			if (mid < right)
			{
				mergeArrays(arr, left, mid, right);
			}
		}
	}
}
