/*
  APPROACH:
  - Array ke unsorted hisse mein se sab se chota element dhoondo.
  - Usay unsorted hisse ki pehli position par swap kar do.
  - Phir sorted hissa ek barh jata hai, aur baqi array par yehi dobara karo.
  - Matlab har baar "select" karte hain ke agla chota kaun sa hai.

  Time: Har case mein O(n^2)   Space: O(1)   Stable: Nahi
  Swaps bohat kam hote hain (sirf n - 1 tak).
*/
void selectionSort(int arr[], int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		int minIndex = i;
		for (int j = i + 1; j < n; j++)
		{
			if (arr[j] < arr[minIndex])
			{
				minIndex = j;
			}
		}
		swap(arr[i], arr[minIndex]);
	}
}
