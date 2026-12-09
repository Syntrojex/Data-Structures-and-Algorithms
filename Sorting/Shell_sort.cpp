/*
  APPROACH:
  - Insertion sort ka improved version hai.
  - Insertion sort sirf paas wale elements ko compare karta hai, is liye door ka chota element
    left tak pohanchne mein bohat der lagata hai.
  - Shell sort pehle bare "gap" par door door ke elements ko sort karta hai (gap = n/2).
  - Phir gap ko half karte jate hain (n/2, n/4, ... 1).
  - Jab gap 1 hota hai to ye normal insertion sort hai, lekin tab tak array lagbhag sorted ho chuka hota hai.

  Time: Gap sequence par depend karta hai (is wali ke liye worst O(n^2), average is se behtar)
  Space: O(1)   Stable: Nahi
*/
void shellSort(int arr[], int n)
{
	for (int gap = n / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < n; i++)
		{
			int temp = arr[i];
			int j = i;

			while (j >= gap && arr[j - gap] > temp)
			{
				arr[j] = arr[j - gap];
				j -= gap;
			}
			arr[j] = temp;
		}
	}
}
