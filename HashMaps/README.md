<h1 align="center">Hash Maps</h1>

Two **Hash Table implementations in C++** built from scratch. One is **Open Addressing** (it uses linear probing, rehashing and four hash functions). The other is **Separate Chaining** (each bucket is an STL `list`).

## 📌 Overview

A hash table keeps data in an array. It uses a **hash function** to change a key into an array index. This gives `O(1)` average time for insert, search and delete.

```text
key = 15, capacity = 5

hash(15) = 15 % 5 = 0

Index:   0     1     2     3     4
       [ 15 ] [   ] [   ] [   ] [   ]
```

Sometimes two different keys give the same index. This is called a **collision**. The two files in this folder solve it in two different ways:

```text
Open Addressing (probe for another free slot in the same array)

   0     1     2     3     4
 [10 ] [15 ] [ 7 ] [   ] [   ]      10 and 15 both want index 0,
   ↑      ↑                         15 moves to the next free slot (1)

Separate Chaining (each index holds a list)

 0 : 10 → 15 → NULL
 1 : NULL
 2 : 7 → 12 → NULL
```

---

# 1. Separate Chaining

`Separate Chaining.cpp` stores only integer keys. Every bucket is a `list<int>`. When keys collide, the code just adds them to the same list.

## 1.1 Class Structure

```cpp
class HashTable {
    int size;
    int count;
    vector<list<int>> table;
};
```

- `size` → how many buckets there are
- `count` → how many keys are stored
- `table` → one `list<int>` for each bucket

---

<details>
<summary><b>hashFunction(int key)</b> — Change a key into a bucket index</summary>

### Purpose

This uses the division method. The extra `+ size` and the second `% size` also give a valid index for negative keys. (In C++, `-3 % 5` is `-3`.)

### Code

```cpp
int hashFunction(int key)
{
    return ((key % size) + size) % size;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>HashTable(int s)</b> — Constructor</summary>

### Purpose

This creates `s` empty buckets. If `s` is zero or negative, it uses size `1` instead.

### Code

```cpp
HashTable(int s)
{
    size = (s > 0) ? s : 1;
    count = 0;
    table.resize(size);
}
```

### Complexity

- Time: `O(size)`
- Space: `O(size)`

</details>

---

<details>
<summary><b>search(int key)</b> — Check if a key exists</summary>

### Purpose

This finds the bucket for the key. Then it checks only the list in that bucket.

### Code

```cpp
bool search(int key)
{
    int index = hashFunction(key);

    for (int x : table[index])
    {
        if (x == key)
        {
            return true;
        }
    }
    return false;
}
```

### Complexity

- Average: `O(1 + α)` where `α = count / size` (load factor)
- Worst: `O(n)` (all keys in one bucket)

</details>

---

<details>
<summary><b>insert(int key)</b> — Add a key</summary>

### Purpose

This skips duplicate keys (it checks with `search()`). If the key is new, it adds the key to the end of the bucket's list.

### Code

```cpp
void insert(int key)
{
    // pehle se maujood ho to dobara insert nahi karte
    if (search(key))
    {
        return;
    }

    int index = hashFunction(key);
    table[index].push_back(key);
    count++;
}
```

### Complexity

- Average: `O(1 + α)`
- Worst: `O(n)`

</details>

---

<details>
<summary><b>remove(int key)</b> — Delete a key</summary>

### Purpose

If the key is not there, this does nothing. If the key is there, it removes the key from its bucket with `list::remove()`.

### Code

```cpp
void remove(int key)
{
    if (!search(key))
    {
        return;
    }

    int index = hashFunction(key);
    table[index].remove(key);
    count--;
}
```

### Complexity

- Average: `O(1 + α)`
- Worst: `O(n)`

</details>

---

<details>
<summary><b>getCount(), isEmpty()</b> — Size information</summary>

### Code

```cpp
int getCount()
{
    return count;
}

bool isEmpty()
{
    return count == 0;
}
```

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>display()</b> — Print every bucket</summary>

### Code

```cpp
void display()
{
    for (int i = 0; i < size; i++)
    {
        cout << i << " : ";
        for (int x : table[i])
        {
            cout << x << " -> ";
        }
        cout << "NULL" << endl;
    }
}
```

### Example Output (`size = 5`, inserts `10, 15, 20, 7, 12`)

```text
0 : 10 -> 15 -> 20 -> NULL
1 : NULL
2 : 7 -> 12 -> NULL
3 : NULL
4 : NULL
```

### Complexity

- Time: `O(size + n)`
- Space: `O(1)`

</details>

---

# 2. Open Addressing

`Open Addressing.cpp` stores `key → value` pairs directly inside one array. When a collision happens, it checks the next slots one by one. This is called **linear probing**. When the table gets too full, it grows by **rehashing** (it builds a bigger table and puts all keys in again).

## 2.1 Class Structure

```cpp
class HashTable {
    enum State { EMPTY, OCCUPIED, DELETED };
    struct Bucket {
        int key;
        int value;
        State state;

        Bucket()
        {
            key = -1;
            value = -1;
            state = EMPTY;
        }
    };

    vector<Bucket> table;
    int count;
    int capacity;
};
```

- `state` → `EMPTY` (never used), `OCCUPIED` (holds a pair) or `DELETED` (a **tombstone**: the slot was used before, but the pair was removed)
- `count` → how many slots are `OCCUPIED`
- `capacity` → total number of slots (always a prime number, default `7`)

```text
Slot states while probing for key 22 (capacity 7, hash = 22 % 7 = 1)

Index:    0         1         2         3
       [EMPTY] [OCCUPIED] [DELETED] [OCCUPIED]
                  key 15    (old)     key 22
                    ↑         ↑          ↑
                collision   skip over   found
```

---

# 3. Helper Functions

<details>
<summary><b>checkPrime(int num)</b> — Prime number test</summary>

### Purpose

This returns `true` if no number from `2` to `num - 2` divides `num`. The code uses it to keep the capacity a prime number. A prime capacity spreads keys better with the division method.

### Code

```cpp
bool checkPrime(int num)
{
    if (num < 2)
    {
        return false;
    }

    for (int i = 2; i < num - 1; i++)
    {
        if (num % i == 0)
        {
            return false;
        }
    }

    return true;
}
```

### Complexity

- Time: `O(n)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>nextPrime(int num)</b> — Smallest prime ≥ num</summary>

### Code

```cpp
int nextPrime(int num)
{
    while (!checkPrime(num))
    {
        num++;
    }

    return num;
}
```

### Complexity

- Time: `O(gap · num)` (small in practice)
- Space: `O(1)`

</details>

---

<details>
<summary><b>loadFactor()</b> — How full the table is</summary>

### Code

```cpp
double loadFactor()
{
    return (double)count / capacity;
}
```

The code counts only `OCCUPIED` slots. It does not count tombstones (`DELETED`).

### Complexity

- Time: `O(1)`
- Space: `O(1)`

</details>

---

<details>
<summary><b>rehashing()</b> — Make the table bigger</summary>

### Purpose

This copies the old table. It sets the new capacity to the next prime number after `capacity * 2`. It builds a new empty table and inserts every `OCCUPIED` entry again. Tombstones are not copied, so they disappear.

### Code

```cpp
void rehashing()
{
    vector<Bucket> old = table;
    capacity = nextPrime(capacity * 2);
    int oldSize = old.size();

    table = vector<Bucket>(capacity);
    count = 0;

    for (int i = 0; i < oldSize; i++)
    {
        if (old[i].state == OCCUPIED)
        {
            insert(old[i].key, old[i].value);
        }
    }
}
```

```text
capacity 7  →  nextPrime(14) = 17

Every key must be re-hashed, because key % 7 and key % 17 differ.
```

### Complexity

- Time: `O(n)` plus the prime search
- Space: `O(n)`

</details>

---

# 4. Hash Functions

The file has four hash functions. **Only `divisionHash()` is used** by `insert()`, `search()` and `remove()`. The other three are only examples.

<details>
<summary><b>divisionHash(int key)</b> — Division method (used)</summary>

### Code

```cpp
// 1. Division Method  h(k) = key % capacity
int divisionHash(int key)
{
    return key % capacity;
}
```

### Note

Here, a negative key gives a negative index. (The Separate Chaining version does not have this problem.) So negative keys are not safe with this code.

### Complexity

- Time: `O(1)`

</details>

---

<details>
<summary><b>multiplicationHash(int key)</b> — Multiplication method</summary>

### Idea

Multiply the key by a constant `A` (Knuth's golden-ratio value). Keep only the part after the decimal point. Then scale it to the table size.

### Code

```cpp
// 2. Multiplication Method (k) = floor( capacity * (key * A) )
int multiplicationHash(int key)
{
    const double A = 0.6180339887; // Knuth's suggested constant (Golden Ratio)
    double product = key * A;
    double fractionalPart = product - floor(product); // Sirf decimal hissa nikalna

    return floor(capacity * fractionalPart);
}
```

### Complexity

- Time: `O(1)`

</details>

---

<details>
<summary><b>midSquare(int key)</b> — Mid-square method</summary>

### Idea

Square the key. Then take the middle digit.

```text
key = 12  →  12 * 12 = 144  →  "144"  →  middle digit '4'  →  4 % capacity
```

### Code

```cpp
// 3. Mid Square Method h(k) = middle_digits(k * k)
int midSquare(int key)
{
    int sq = key * key;            // Step 1: Square nikala (e.g. 12 * 12 = 144)
    string s = to_string(sq);      // Step 2: String mein badla ("144")
    int mid = s.length() / 2;      // Step 3: Beech ka index nikala (3 / 2 = 1)
    return (s[mid] - '0') % capacity;           // Step 4: Beech wala digit wapas int mein return kr diya ('4' -> 4)
}
```

### Note

`key * key` is an `int`. For large keys, the result is too big for an `int` (overflow).

### Complexity

- Time: `O(d)` where `d` is the number of digits

</details>

---

<details>
<summary><b>foldingHash(long long key)</b> — Folding method</summary>

### Idea

Split the key into pieces of 2 digits. Add the pieces. Then take `% capacity`.

```text
key = 123456  →  56 + 34 + 12 = 102  →  102 % capacity
```

### Code

```cpp
// 4. Folding Method h(k) = (part1 + part2 + part3 + ...) % capacity
int foldingHash(long long key)
{
    int sum = 0;

    // Key ke 2-2 digits ke tukre karke add karna
    while (key > 0) {
        sum += key % 100; // Aakhri 2 digits add karein
        key /= 100;       // Aakhri 2 digits hata dein
    }

    return sum % capacity;
}
```

### Complexity

- Time: `O(d)`

</details>

---

# 5. Constructor and Size

<details>
<summary><b>HashTable(int size = 7), size(), empty()</b></summary>

### Code

```cpp
HashTable(int size = 7)
{
    capacity = size;
    count = 0;
    table.resize(capacity);
}

int size() const
{
    return count;
}

bool empty()
{
    return count == 0;
}
```

### Complexity

- Constructor: `O(capacity)`
- `size()` and `empty()`: `O(1)`

</details>

---

# 6. Insertion

<details>
<summary><b>insert(int key, int value)</b> — Insert or update a pair</summary>

### Purpose

1. It calls `remove(key)` first. So if the key already exists, the new value replaces the old value.
2. If the load factor (how full the table is) is above `0.7`, it rehashes the table.
3. It starts at `divisionHash(key)` and checks `hashIndex + i` (linear probing). It stops at the first slot that is **not `OCCUPIED`** (`EMPTY` or `DELETED`).

### Code

```cpp
bool insert(int key, int value)
{
    // 1. Agar key pehle se maujood hai, toh purani entry delete kar dein
    remove(key);

    if (loadFactor() > 0.7)
    {
        rehashing();
    }

    int hashIndex = divisionHash(key);
    for (int i = 0; i < capacity; i++)
    {
        int current = (hashIndex + i) % capacity;
        if (table[current].state != OCCUPIED)
        {
            table[current].key = key;
            table[current].value = value;
            table[current].state = OCCUPIED;
            count++;
            return true;
        }
    }

    return false;
}
```

```text
capacity = 7, insert(10), insert(17):

10 % 7 = 3  →  index 3 free        [ _ _ _ 10 _ _ _ ]
17 % 7 = 3  →  index 3 taken, try 4 [ _ _ _ 10 17 _ _ ]
```

### Return Value

- `true` if the pair was inserted
- `false` if it checked every slot and none was free

### Complexity

- Average: `O(1)`
- Worst: `O(n)` (long probe chain); a rehash makes one call `O(n)`

</details>

---

# 7. Searching

<details>
<summary><b>search(int key, int& value)</b> — Find a key</summary>

### Purpose

This starts at the hashed index and probes forward. It gives the value back through the reference parameter `value`. The function returns whether it found the key.

- `EMPTY` slot → the key cannot be later in the probe chain, so stop and return `false`
- `OCCUPIED` slot with the same key → copy the value and return `true`
- `DELETED` slot → keep probing (the key may be after the tombstone)

### Code

```cpp
// & is liye kio k key ko search kren ge or jo valuer us key pr ho gi use main me reference se return kren ge
bool search(int key, int& value)
{
    int hashIndex = divisionHash(key);

    for (int i = 0; i < table.size(); i++)
    {
        int current = (hashIndex + i) % capacity; // Linear Probing

        if (table[current].state == EMPTY)
        {
            return false;
        }

        if (table[current].state == OCCUPIED && table[current].key == key)
        {
            value = table[current].value;
            return true;
        }

        // DELETED pr continue hi rhe ga
    }

    return false;
}
```

### Complexity

- Average: `O(1)`
- Worst: `O(n)`

</details>

---

# 8. Deletion

<details>
<summary><b>remove(int key)</b> — Delete a key (tombstone)</summary>

### Purpose

This finds the key with the same probing rule as `search()`. Then it marks the slot `DELETED`, not `EMPTY`. If we set the slot to `EMPTY`, we could not reach other keys that were placed after it in the probe chain.

### Code

```cpp
bool remove(int key)
{
    int index = divisionHash(key);

    for (int i = 0; i < table.size(); i++)
    {
        int current = (index + i) % capacity;

        if (table[current].state == EMPTY)
        {
            return false;
        }

        if (table[current].state == OCCUPIED && table[current].key == key)
        {
            table[current].state = DELETED;
            count--;
            return true;
        }
    }

    return false;
}
```

```text
Before remove(10):  [ _ _ _ 10 17 _ _ ]
After  remove(10):  [ _ _ _ DEL 17 _ _ ]    search(17) still works
```

### Complexity

- Average: `O(1)`
- Worst: `O(n)`

</details>

---

# 9. Display

<details>
<summary><b>display()</b> — Print the whole table</summary>

### Code

```cpp
void display()
{
    cout << "\nIndex\tKey\tValue\tState" << endl;
    for (int i = 0; i < table.size(); i++)
    {
        // First Printed Index
        cout << i << "\t";

        // agar occipied ha yani koi na koi value pri ha to us ki key or value or state print kr di
        if (table[i].state == OCCUPIED)
        {
            cout << table[i].key << "\t" << table[i].value << "\t" << table[i].state << endl;
        }

        // agar deleted ha to sirf state show kr do
        else if (table[i].state == DELETED)
        {
            cout << "-\t-\tDELETED" << endl;
        }

        // agar empty to sirf state
        else
        {
            cout << "-\t-\tEMPTY" << endl;
        }
        cout << endl;
    }
}
```

### Note

For an occupied slot, the code prints the state as its enum number (`1` for `OCCUPIED`), not as a word.

### Complexity

- Time: `O(capacity)`
- Space: `O(1)`

</details>

---

# 10. Destructor

<details>
<summary><b>~HashTable()</b></summary>

### Code

```cpp
~HashTable()
{
    table.clear();
}
```

`vector` frees its own memory. So the `clear()` call is not needed, but it does no harm.

### Complexity

- Time: `O(capacity)`
- Space: `O(1)`

</details>

---

# 11. Complete Function Checklist

### Separate Chaining
- `hashFunction()`
- Constructor
- `search()`
- `insert()`
- `remove()`
- `getCount()`
- `isEmpty()`
- `display()`

### Open Addressing
- `checkPrime()`
- `nextPrime()`
- `loadFactor()`
- `divisionHash()`
- `multiplicationHash()` *(unused)*
- `midSquare()` *(unused)*
- `foldingHash()` *(unused)*
- `rehashing()`
- Constructor, `size()`, `empty()`
- `insert()`
- `search()`
- `remove()`
- `display()`
- Destructor

---

# 12. Complexity Cheat Sheet

| Operation | Separate Chaining (avg) | Open Addressing (avg) | Worst case |
|---|---|---|---|
| Insert | `O(1)` | `O(1)` | `O(n)` |
| Search | `O(1)` | `O(1)` | `O(n)` |
| Delete | `O(1)` | `O(1)` | `O(n)` |
| Rehash | not done | `O(n)` | `O(n)` |
| Space | `O(size + n)` | `O(capacity)` | - |

---

# 13. Separate Chaining vs Open Addressing

| Point | Separate Chaining | Open Addressing |
|---|---|---|
| Collision handling | Append to the bucket's list | Probe for another slot in the array |
| What is stored | Key only (in this code) | Key and value |
| Extra memory | List nodes (pointers) | None, but the table must stay partly empty |
| Load factor | Can go above 1 | Must stay below 1 (this code rehashes at `> 0.7`) |
| Deletion | Remove from the list | Needs a `DELETED` tombstone |
| Resizing | No rehashing in this code | `rehashing()` to the next prime ≥ `2 × capacity` |
| Cache behaviour | Worse (linked nodes) | Better (contiguous array) |
| Main weakness | Long chains if keys cluster | Primary clustering with linear probing |

---

# 14. Important Concepts

- **Collision:** two keys get the same hash index.
- **Load factor** `α = count / capacity`. A lower load factor is faster, so keep it low.
- **Linear probing:** try `h`, `h+1`, `h+2`, ... (go back to the start with `% capacity`). It is simple, but it causes **primary clustering** (long groups of occupied slots next to each other).
- **Tombstone:** the `DELETED` state keeps probe chains unbroken after a removal.
- **Prime capacity:** with the division method, a prime table size spreads keys more evenly.
- **Update by delete + insert:** `insert()` removes the old key first. So a key is never stored twice.
- **Negative keys:** they are safe in Separate Chaining (`hashFunction()` fixes the sign). They are not safe in Open Addressing (`divisionHash()` can return a negative index).

---

# 15. Operation Categories

### Hash Functions
- `hashFunction()`
- `divisionHash()`, `multiplicationHash()`, `midSquare()`, `foldingHash()`

### Insertion
- `insert()`

### Searching
- `search()`

### Deletion
- `remove()`

### Resizing
- `loadFactor()`
- `rehashing()`
- `nextPrime()`, `checkPrime()`

### Utility
- `size()`, `empty()`, `getCount()`, `isEmpty()`
- `display()`
