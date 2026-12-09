/*
  APPROACH:
  - Jaise taash ke patte hath mein sort karte hain.
  - Left ka hissa hamesha sorted maan lo (shuru mein sirf pehla element).
  - Agla element (key) uthao, aur sorted hisse mein uski sahi jagah dhoondo.
  - Jo elements key se bare hain unhe ek step right shift karo, phir key ko khali jagah par rakh do.

  Time: Worst O(n^2), Best O(n)   Space: O(1)   Stable: Haan
  Chhote ya lagbhag sorted arrays ke liye bohat acha hai.
*/
void insertionSort(int arr[], int n)
{
	for (int i = 1; i < n; i++)
	{
		int key = arr[i];
		int j = i - 1;

		while (j >= 0 && arr[j] > key)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
	}
}
