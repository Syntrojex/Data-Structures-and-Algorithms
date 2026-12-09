/*
  APPROACH: Digit by digit sorting (comparison nahi hota)
  1. Pehle sab numbers ko sirf unke ones digit (aakhri digit) par sort karo.
  2. Phir tens digit par, phir hundreds par... jab tak sab se bare number ke digits khatam na ho jayen.
  3. Har digit par sorting ke liye counting sort use hota hai, jo STABLE hona zaroori hai
     (taake pichli digit ki sorting kharab na ho).
  Example: {170, 45, 75, 90}
    ones par sort   -> 170 90 45 75
    tens par sort   -> 45 170 75 90
    hundreds par    -> 45 75 90 170

  Time: O(d * (n + 10)) (d = sab se bare number ke digits)   Space: O(n)   Stable: Haan
*/
void countByDigit(int arr[], int n, int exp)
{
	int* output = new int[n];
	int count[10] = {0};

	// is digit (exp = 1, 10, 100...) ke hisaab se ginti karo
	for (int i = 0; i < n; i++)
	{
		count[(arr[i] / exp) % 10]++;
	}
	// cumulative count: ab count[d] batata hai ke digit d wale elements output mein kahan tak jayenge
	for (int i = 1; i < 10; i++)
	{
		count[i] += count[i - 1];
	}
	// peeche se chalo taake stable rahe
	for (int i = n - 1; i >= 0; i--)
	{
		int digit = (arr[i] / exp) % 10;
		output[count[digit] - 1] = arr[i];
		count[digit]--;
	}
	for (int i = 0; i < n; i++)
	{
		arr[i] = output[i];
	}

	delete[] output;
}

void radixSort(int arr[], int n)
{
	int maxVal = arr[0];
	for (int i = 1; i < n; i++)
	{
		if (arr[i] > maxVal)
		{
			maxVal = arr[i];
		}
	}

	// ones, tens, hundreds... har digit par sort
	for (int exp = 1; maxVal / exp > 0; exp *= 10)
	{
		countByDigit(arr, n, exp);
	}
}
