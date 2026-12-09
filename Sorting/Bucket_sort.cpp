/*
  APPROACH: Numbers ko buckets (dibbon) mein baant kar sort karna
  1. n buckets banao.
  2. Har number ko uski value ke hisaab se kisi bucket mein daalo
     (chote numbers pehle buckets mein, bare numbers aakhri buckets mein):
     index = arr[i] * n / (maxVal + 1)
  3. Har bucket ko alag se sort karo (yahan insertion sort, kyunke bucket mein elements kam hote hain).
  4. Buckets ko 0 se aakhri tak order mein array mein wapas likh do.

  Time: Average O(n + k) jab numbers barabar phele hon, Worst O(n^2) jab sab ek hi bucket mein aa jayen
  Space: O(n)   Stable: Haan (insertion sort stable hai)
*/
void bucketSort(int arr[], int n)
{
	int maxVal = arr[0];
	for (int i = 1; i < n; i++)
	{
		if (arr[i] > maxVal)
		{
			maxVal = arr[i];
		}
	}

	vector<vector<int>> buckets(n);

	// Step 1: har number ko uski bucket mein daalo
	for (int i = 0; i < n; i++)
	{
		int index = (long long)arr[i] * n / (maxVal + 1);
		buckets[index].push_back(arr[i]);
	}

	int k = 0;
	for (int i = 0; i < n; i++)
	{
		// Step 2: har bucket ko insertion sort se sort karo
		for (int j = 1; j < (int)buckets[i].size(); j++)
		{
			int key = buckets[i][j];
			int m = j - 1;
			while (m >= 0 && buckets[i][m] > key)
			{
				buckets[i][m + 1] = buckets[i][m];
				m--;
			}
			buckets[i][m + 1] = key;
		}

		// Step 3: sorted bucket ko array mein wapas daalo
		for (int j = 0; j < (int)buckets[i].size(); j++)
		{
			arr[k++] = buckets[i][j];
		}
	}
}

// only for positive numbers
