# Sorting Algorithms

A complete collection of **11 sorting algorithms in C++**: Bubble, Selection, Insertion, Shell, Merge, Quick, Heap, Counting, Bucket, Radix, and Tim Sort. Each one is written from scratch on a plain `int` array. Each one comes with a dry run, code, and complexity analysis.

## 📌 Overview

Sorting means putting elements in a fixed order (here, small to big). Every function below takes the array `arr` and its size `n`. The recursive ones (functions that call themselves) take `left`/`right` or `low`/`high` bounds instead. Each function sorts the array **in place**, which means it changes the same array. Some of them still use extra memory while they work. The algorithms fall into three families. The first family is simple quadratic sorts. The second is efficient divide-and-conquer and heap sorts. The third is non-comparison sorts, which never compare two elements.

```text
Before:  [ 5 | 2 | 4 | 1 | 3 ]
              sort(arr, n)
After:   [ 1 | 2 | 3 | 4 | 5 ]
```

```text
Simple (O(n²))      ->  Bubble, Selection, Insertion
Improved            ->  Shell
Efficient           ->  Merge, Quick, Heap, Tim
Non-comparison      ->  Counting, Bucket, Radix
```

---

# 1. Bubble Sort

<details>
<summary><b>bubbleSort()</b> — Swap neighbouring elements again and again</summary>

### Idea

Compare two neighbouring elements. If the left one is bigger, swap them. After every pass, the biggest remaining element "bubbles" to the end. So each next pass checks one element less (`n - i - 1`). If a whole pass makes no swap, the array is already sorted. Then the loop stops early.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]

Pass 1: [2, 4, 1, 3 | 5]    5 bubbled to the end
Pass 2: [2, 1, 3 | 4, 5]
Pass 3: [1, 2 | 3, 4, 5]
Pass 4: no swap -> break

Result: [1, 2, 3, 4, 5]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n)` (already sorted, the `swapped` flag stops after one pass)
- Average: `O(n²)`
- Worst: `O(n²)`
- Space: `O(1)`
- Stable: **Yes** (equal elements are never swapped)

</details>

---

# 2. Selection Sort

<details>
<summary><b>selectionSort()</b> — Find the smallest element and put it in its place</summary>

### Idea

Find the smallest element in the unsorted part. Swap it into the first position of that part. The sorted part grows by one element in each pass. The code makes at most `n - 1` swaps. That is very few compared to Bubble Sort.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]

i = 0: min = 1  -> swap with index 0 -> [1 | 2, 4, 5, 3]
i = 1: min = 2  -> already in place   -> [1, 2 | 4, 5, 3]
i = 2: min = 3  -> swap with index 2  -> [1, 2, 3 | 5, 4]
i = 3: min = 4  -> swap with index 3  -> [1, 2, 3, 4 | 5]

Result: [1, 2, 3, 4, 5]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n²)` (it always scans the whole unsorted part)
- Average: `O(n²)`
- Worst: `O(n²)`
- Space: `O(1)`
- Stable: **No** (the long-distance swap can jump an element over an equal one)
- Swaps: at most `n - 1`

</details>

---

# 3. Insertion Sort

<details>
<summary><b>insertionSort()</b> — Put each element in its correct position</summary>

### Idea

This works like sorting playing cards in your hand. The left part is always sorted. At the start, it is just the first element. Pick the next element (`key`). Move every bigger element of the sorted part one step to the right. Then put `key` into the gap.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]

key = 2: [5 | 2, 4, 1, 3]  ->  [2, 5 | 4, 1, 3]
key = 4: [2, 5 | 4, 1, 3]  ->  [2, 4, 5 | 1, 3]
key = 1: [2, 4, 5 | 1, 3]  ->  [1, 2, 4, 5 | 3]
key = 3: [1, 2, 4, 5 | 3]  ->  [1, 2, 3, 4, 5]

Result: [1, 2, 3, 4, 5]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n)` (already sorted, the `while` loop never runs)
- Average: `O(n²)`
- Worst: `O(n²)` (reverse sorted)
- Space: `O(1)`
- Stable: **Yes** (only strictly bigger elements are shifted)
- Great for small or nearly sorted arrays

</details>

---

# 4. Shell Sort

<details>
<summary><b>shellSort()</b> — Insertion sort with gaps that get smaller</summary>

### Idea

This is a better version of Insertion Sort. Plain Insertion Sort moves a small element that is far away only one step at a time. Shell Sort first sorts elements that are `gap` positions apart. The gap starts at `n / 2`. Then the gap becomes half as big each time (`n/2, n/4, ... 1`). When the gap reaches 1, it is a normal Insertion Sort. But by then the array is almost sorted, so it finishes quickly.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]   (n = 5)

gap = 2:
  i = 2: compare 4 with 5      -> [4, 2, 5, 1, 3]
  i = 3: compare 1 with 2      -> [4, 1, 5, 2, 3]
  i = 4: compare 3 with 5, 4   -> [3, 1, 4, 2, 5]

gap = 1 (plain insertion sort):
  -> [1, 3, 4, 2, 5]
  -> [1, 2, 3, 4, 5]

Result: [1, 2, 3, 4, 5]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n log n)` (already sorted, every gap pass only compares)
- Average: depends on the gap sequence (better than `O(n²)` in practice)
- Worst: `O(n²)` for the `n/2, n/4, ... 1` gap sequence used here
- Space: `O(1)`
- Stable: **No** (far-apart swaps can reorder equal elements)

</details>

---

# 5. Merge Sort

<details>
<summary><b>mergeSort()</b> — Split the array, then join the sorted halves</summary>

### Idea

This uses Divide and Conquer. Split the array at `mid`. Sort both halves with recursion (one element alone is already sorted). Then merge the two sorted halves. To merge, keep taking the smaller front element. `mergeArrays()` copies both halves into temporary arrays `L` and `R`. Then it merges them back into `arr`. Call it as `mergeSort(arr, 0, n - 1)`.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]

Divide:
              [5, 2, 4, 1, 3]
              /             \
        [5, 2, 4]          [1, 3]
        /       \          /    \
     [5, 2]     [4]      [1]    [3]
     /    \
   [5]    [2]

Merge:
   [5] + [2]      -> [2, 5]
   [2, 5] + [4]   -> [2, 4, 5]
   [1] + [3]      -> [1, 3]
   [2, 4, 5] + [1, 3] -> [1, 2, 3, 4, 5]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n log n)`
- Average: `O(n log n)`
- Worst: `O(n log n)`
- Space: `O(n)` (temporary arrays `L` and `R`, plus `O(log n)` recursion)
- Stable: **Yes** (`<=` takes the left element first on ties)

</details>

---

# 6. Quick Sort

<details>
<summary><b>quickSort()</b> — Split the array around a pivot</summary>

### Idea

This uses Divide and Conquer. Choose the last element as the **pivot** (the element you compare all others with). Then `partitionArray()` moves smaller elements to the left and bigger elements to the right. The pivot ends up in its final position. Repeat the same steps on the left part and the right part. Unlike Merge Sort, there is no merging step. All the work happens while partitioning. Call it as `quickSort(arr, 0, n - 1)`.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]    pivot = 3 (last)

partition: [2, 1 | 3 | 5, 4]    pivot 3 is at its final index 2

left  [2, 1]  pivot = 1  ->  [1, 2]
right [5, 4]  pivot = 4  ->  [4, 5]

Result: [1, 2, 3, 4, 5]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n log n)`
- Average: `O(n log n)`
- Worst: `O(n²)` (pivot is always the smallest or largest element, e.g. an already sorted array, because the last element is the pivot)
- Space: `O(log n)` average recursion stack (`O(n)` worst case)
- Stable: **No** (partition swaps jump over equal elements)

</details>

---

# 7. Heap Sort

<details>
<summary><b>heapSort()</b> — Build a max heap and take out the maximum</summary>

### Idea

This uses a **max heap** (a tree where every parent is bigger than its children). The heap is stored inside the array itself. The children of index `i` are at `2i + 1` and `2i + 2`. First, build a max heap from the whole array. Then repeat these steps. Swap the root (the maximum) with the last element of the heap. Make the heap one element smaller. Call `heapify()` on the root to fix the heap.

### Dry Run

```text
Array: [5, 2, 4, 1, 3]

Build max heap:  [5, 3, 4, 1, 2]

Swap root with last, shrink heap, heapify:
  [2, 3, 4, 1 | 5]  -> heapify -> [4, 3, 2, 1 | 5]
  [1, 3, 2 | 4, 5]  -> heapify -> [3, 1, 2 | 4, 5]
  [2, 1 | 3, 4, 5]  -> heapify -> [2, 1 | 3, 4, 5]
  [1 | 2, 3, 4, 5]

Result: [1, 2, 3, 4, 5]
```

### Code

```cpp
void heapify(int arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
    {
        largest = left;
    }
    if (right < n && arr[right] > arr[largest])
    {
        largest = right;
    }

    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n)
{
    // Step 1: max heap banao
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }

    // Step 2: sab se bara element aakhir mein bhejte jao
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}
```

### Complexity

- Best: `O(n log n)`
- Average: `O(n log n)`
- Worst: `O(n log n)`
- Space: `O(1)` extra array space (`heapify()` is recursive, so `O(log n)` stack)
- Stable: **No**

</details>

---

# 8. Counting Sort

<details>
<summary><b>countingSort()</b> — Count how many times each value appears</summary>

### Idea

This is a **non-comparison** sort, so it never compares two elements. Find the maximum value. Create a `count` array of size `maxVal + 1`. Count how many times each number appears. Then go through `count` from `0` to `maxVal`. Write each value back into the array `count[v]` times.

> **Limitation:** it works only for **non-negative integers**, because the values are used as array indexes. It wastes memory when `maxVal` is very large. The array must not be empty, because the code reads `arr[0]`.

### Dry Run

```text
Array: [4, 2, 2, 0, 3]     maxVal = 4

index: 0  1  2  3  4
count: 1  0  2  1  1

Write back: 0 (x1), 2 (x2), 3 (x1), 4 (x1)

Result: [0, 2, 2, 3, 4]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n + k)` where `k = maxVal`
- Average: `O(n + k)`
- Worst: `O(n + k)`
- Space: `O(k)`
- Stable: **No** in this simple version (it rewrites plain values instead of placing the original elements)
- Non-negative integers only

</details>

---

# 9. Bucket Sort

<details>
<summary><b>bucketSort()</b> — Put numbers into buckets, then sort each bucket</summary>

### Idea

Create `n` buckets. Put each number in a bucket with `index = arr[i] * n / (maxVal + 1)`. This sends small numbers to the first buckets and big numbers to the last buckets. Sort every bucket with Insertion Sort, because buckets are small. Then copy the buckets back into the array in order.

> **Limitation:** it works for **non-negative** numbers only (the code comment says positive numbers). The array must not be empty. It is fast when the values are spread evenly.

### Dry Run

```text
Array: [29, 25, 3, 49, 9]    n = 5, maxVal = 49  ->  index = value * 5 / 50

Bucket 0: [3, 9]
Bucket 1: []
Bucket 2: [29, 25]   -> insertion sort -> [25, 29]
Bucket 3: []
Bucket 4: [49]

Concatenate: [3, 9, 25, 29, 49]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n + k)` (values spread evenly, `k` = number of buckets)
- Average: `O(n + k)`
- Worst: `O(n²)` (all elements fall into one bucket, then Insertion Sort does all the work)
- Space: `O(n)`
- Stable: **Yes** (elements keep their order inside a bucket and Insertion Sort is stable)
- Non-negative numbers only

</details>

---

# 10. Radix Sort

<details>
<summary><b>radixSort()</b> — Sort one digit at a time</summary>

### Idea

This is a **non-comparison** sort. First, sort all numbers by their ones digit. Then sort by the tens digit, then the hundreds digit, and so on. Stop when you finish the digits of the maximum value. Each digit pass is a stable Counting Sort (`countByDigit()`). Stable means equal elements keep their order. This keeps the work of the earlier passes safe. `exp` is `1, 10, 100, ...`.

> **Limitation:** it works for **non-negative integers** only. The array must not be empty.

### Dry Run

```text
Array: [170, 45, 75, 90]

ones digit     -> [170, 90, 45, 75]
tens digit     -> [45, 170, 75, 90]
hundreds digit -> [45, 75, 90, 170]

Result: [45, 75, 90, 170]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(d · (n + 10))`, where `d` = number of digits of the largest number
- Average: `O(d · (n + 10))`
- Worst: `O(d · (n + 10))`
- Space: `O(n)` (the `output` array)
- Stable: **Yes**
- Non-negative integers only

</details>

---

# 11. Tim Sort

<details>
<summary><b>timSort()</b> — Insertion sort on small runs, then merge them</summary>

### Idea

This is a **hybrid**, which means it mixes Insertion Sort and Merge Sort. Step 1: split the array into small chunks (`RUN = 4`). Sort each chunk with Insertion Sort using `insertionSortRange()`. Step 2: merge neighbouring runs with `mergeArrays()`. The merge size doubles in each round (`RUN`, `2·RUN`, `4·RUN`, ...). Stop when the whole array is one sorted run.

> **Note:** this is a **simplified** Tim Sort. The real one (used by Python and Java) finds natural runs that already exist in the data. It also uses a run size of 32 or 64, and it has a galloping mode. Here `RUN` is small, so even short arrays go through the merge phase.

### Dry Run

```text
Array: [9, 4, 7, 1, 8, 2, 6, 3, 5, 0]    RUN = 4

Step 1 (insertion sort each run):
  [9, 4, 7, 1] -> [1, 4, 7, 9]
  [8, 2, 6, 3] -> [2, 3, 6, 8]
  [5, 0]       -> [0, 5]

Step 2 (merge, size = 4):
  [1, 4, 7, 9] + [2, 3, 6, 8] -> [1, 2, 3, 4, 6, 7, 8, 9]
  [0, 5] has no partner -> skipped

Step 2 (merge, size = 8):
  [1, 2, 3, 4, 6, 7, 8, 9] + [0, 5] -> [0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
```

### Code

```cpp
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
```

### Complexity

- Best: `O(n log n)` in this simplified code (the runs are always merged, even if the array is already sorted; real Tim Sort reaches `O(n)`)
- Average: `O(n log n)`
- Worst: `O(n log n)`
- Space: `O(n)` (temporary arrays in `mergeArrays()`)
- Stable: **Yes**
- Uses a fixed `RUN = 4` instead of the real 32 or 64

</details>

---

# 12. Complete Function Checklist

| # | Function | Category |
|---|---|---|
| 1 | `bubbleSort()` | Bubble Sort |
| 2 | `selectionSort()` | Selection Sort |
| 3 | `insertionSort()` | Insertion Sort |
| 4 | `shellSort()` | Shell Sort |
| 5 | `mergeArrays()` | Merge Sort Helper |
| 6 | `mergeSort()` | Merge Sort |
| 7 | `partitionArray()` | Quick Sort Helper |
| 8 | `quickSort()` | Quick Sort |
| 9 | `heapify()` | Heap Sort Helper |
| 10 | `heapSort()` | Heap Sort |
| 11 | `countingSort()` | Counting Sort |
| 12 | `bucketSort()` | Bucket Sort |
| 13 | `countByDigit()` | Radix Sort Helper |
| 14 | `radixSort()` | Radix Sort |
| 15 | `insertionSortRange()` | Tim Sort Helper |
| 16 | `mergeArrays()` | Tim Sort Helper (same as Merge Sort) |
| 17 | `timSort()` | Tim Sort |

---

# 13. Complexity Comparison

| Algorithm | Best | Average | Worst | Space | Stable | In-place | Notes |
|---|---|---|---|---|---|---|---|
| Bubble Sort | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Yes | Yes | Early exit when no swap |
| Selection Sort | `O(n²)` | `O(n²)` | `O(n²)` | `O(1)` | No | Yes | At most `n - 1` swaps |
| Insertion Sort | `O(n)` | `O(n²)` | `O(n²)` | `O(1)` | Yes | Yes | Good for small / nearly sorted data |
| Shell Sort | `O(n log n)` | depends on gaps | `O(n²)` | `O(1)` | No | Yes | Gaps `n/2, n/4, ... 1` |
| Merge Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | Yes | No | Temporary arrays `L` and `R` |
| Quick Sort | `O(n log n)` | `O(n log n)` | `O(n²)` | `O(log n)` | No | Yes | Last element as pivot |
| Heap Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(1)` | No | Yes | Recursive `heapify()` uses `O(log n)` stack |
| Counting Sort | `O(n + k)` | `O(n + k)` | `O(n + k)` | `O(k)` | No | No | Non-negative integers, `k = maxVal` |
| Bucket Sort | `O(n + k)` | `O(n + k)` | `O(n²)` | `O(n)` | Yes | No | Non-negative numbers, best for evenly spread data |
| Radix Sort | `O(d(n + 10))` | `O(d(n + 10))` | `O(d(n + 10))` | `O(n)` | Yes | No | Non-negative integers, `d` = digits |
| Tim Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` | Yes | No | Simplified version, `RUN = 4` |

---

# 14. Important Concepts

- **Stable sort** keeps equal elements in their original order. Bubble, Insertion, Merge, Bucket, Radix, and Tim Sort are stable here. Selection, Shell, Quick, Heap, and (this simple) Counting Sort are not stable.
- **In-place sort** uses only `O(1)` (or very little) extra memory. Bubble, Selection, Insertion, Shell, Quick, and Heap Sort sort inside the array. Merge, Counting, Bucket, Radix, and Tim Sort need extra arrays.
- Merge Sort and Heap Sort always take `O(n log n)`, in every case. Quick Sort is usually the fastest in practice. But it becomes slow (`O(n²)`) when the pivot is always the smallest or biggest element. An already sorted array with the last element as pivot is an example.
- Counting, Bucket, and Radix Sort use values as indexes or digits. So these versions work only for **non-negative integers**, and the array must not be empty. Counting Sort wastes memory when `maxVal` is huge.
- Radix Sort needs a **stable** inner sort. For this reason, `countByDigit()` goes through the array from the back.
- Insertion Sort is also a building block of Shell Sort, Bucket Sort (it sorts each bucket), and Tim Sort (it sorts each run).
- `mergeArrays()` in `Tim_sort.cpp` is the same function as in `Merge_sort.cpp`.

### When to choose which

| Situation | Good choice |
|---|---|
| Very small array | Insertion Sort |
| Nearly sorted array | Insertion Sort (or Bubble Sort with early exit) |
| Need guaranteed `O(n log n)` and stability | Merge Sort |
| Need guaranteed `O(n log n)` with no extra array | Heap Sort |
| Fast general-purpose sorting in memory | Quick Sort |
| Small range of non-negative integers | Counting Sort |
| Evenly distributed numbers | Bucket Sort |
| Many integers with a limited number of digits | Radix Sort |
| Real-world mixed data (what Python and Java use) | Tim Sort (the real one) |
| Learning the basic idea of sorting | Bubble / Selection Sort |

---

# 15. Algorithm Categories

### Comparison-Based Sorts
- Bubble Sort
- Selection Sort
- Insertion Sort
- Shell Sort
- Merge Sort
- Quick Sort
- Heap Sort
- Tim Sort

In the worst case, comparison sorts can never be faster than `O(n log n)`.

### Non-Comparison Sorts
- Counting Sort
- Bucket Sort (uses Insertion Sort inside buckets)
- Radix Sort

These sorts use values or digits directly. They can reach linear time when the conditions are right.

### Simple (Quadratic) Sorts
- Bubble Sort
- Selection Sort
- Insertion Sort

### Divide and Conquer
- Merge Sort
- Quick Sort

### Heap-Based
- Heap Sort

### Hybrid
- Tim Sort (Insertion Sort + Merge Sort)
- Shell Sort (Insertion Sort with gaps)

### Stable vs Unstable
- Stable: Bubble, Insertion, Merge, Bucket, Radix, Tim
- Unstable: Selection, Shell, Quick, Heap, Counting (simple version)

### In-Place vs Extra Memory
- In-place: Bubble, Selection, Insertion, Shell, Quick, Heap
- Extra memory: Merge, Counting, Bucket, Radix, Tim
