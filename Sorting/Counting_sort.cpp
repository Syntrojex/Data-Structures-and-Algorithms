/* Only for non-negative numbers
  APPROACH: Comparison nahi karta, ginti (count) karta hai
  1. Array mein sab se bara number (maxVal) dhoondo.
  2. Ek count array banao jiska size maxVal + 1 ho. count[x] mein likho ke number x kitni baar aaya.
  3. Count array ko 0 se maxVal tak chalao, aur har number x ko count[x] baar wapas arr mein likh do.
  Example: arr = {3, 1, 3, 0} -> count = {1, 1, 0, 2} -> output = 0 1 3 3

  Time: O(n + k) (k = maxVal)   Space: O(k)   Stable: Is simple version mein nahi
  Tab acha hai jab numbers ki range (maxVal) chhoti ho. Range bohat bari ho to memory zaya hoti hai.
*/
void countingSort(int arr[], int n)
{
	int maxVal = arr[0];
	for (int i = 1; i < n; i++)
	{
		if (arr[i] > maxVal)
		{
			maxVal = arr[i];
		}
	}

	int* count = new int[maxVal + 1]();   // () se sab 0 ho jata hai

	for (int i = 0; i < n; i++)
	{
		count[arr[i]]++;
	}

	int index = 0;
	for (int v = 0; v <= maxVal; v++)
	{
		while (count[v] > 0)
		{
			arr[index++] = v;
			count[v]--;
		}
	}

	delete[] count;
}
