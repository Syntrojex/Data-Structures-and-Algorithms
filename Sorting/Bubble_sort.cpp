/*
  APPROACH:
  - Paas paas wale (adjacent) elements ko compare karte hain.
  - Agar left wala right se bara ho to dono ko swap kar dete hain.
  - Har pass ke baad sab se bara element aakhir mein "bubble" ho kar pohanch jata hai.
  - Isliye har agle pass mein ek element kam check karna parta hai (n - i - 1).
  - Agar kisi pass mein koi swap na ho to array sorted hai, wahin ruk jao.

  Time: Worst O(n^2), Best O(n) (already sorted)   Space: O(1)   Stable: Haan
*/
void bubbleSort(int arr[], int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		bool swapped = false;
		for (int j = 0; j < n - i - 1; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				swap(arr[j], arr[j + 1]);
				swapped = true;
			}
		}
		if (!swapped)
		{
			break;
		}
	}
}
