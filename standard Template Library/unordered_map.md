
# C++ Unordered Map (`std::unordered_map`)

The `std::unordered_map` container stores data in key-value pairs using hashing. Each key must be unique, and elements are not stored in sorted order.

## 1. Declaration

<details>
<summary><b>Creating an Unordered Map</b></summary>
<br>

```cpp
#include <unordered_map>

unordered_map<int, string> mp;

mp[1] = "Apple";
mp[2] = "Banana";
```

Syntax:

```cpp
unordered_map<key_type, value_type> name;
```

</details>

## 2. Inserting and Updating Elements

<details>
<summary><b>operator[]</b></summary>
<br>

```cpp
mp[3] = "Mango";   // Insert
mp[3] = "Orange";  // Update
```

- Inserts a key if it does not exist.
- Updates its value if the key already exists.
- Creates a default-initialized value when accessing a missing key.

</details>

<details>
<summary><b>insert() and emplace()</b></summary>
<br>

```cpp
mp.insert({4, "Grapes"});

mp.emplace(5, "Peach");
```

Both insert key-value pairs if the key does not already exist.

</details>

## 3. Accessing Elements

<details>
<summary><b>Using [] and at()</b></summary>
<br>

```cpp
cout << mp[1];

cout << mp.at(2);
```

- `mp[key]` accesses or inserts a key.
- `mp.at(key)` accesses an existing key.
- `at()` throws an exception if the key does not exist.

</details>

## 4. Searching Elements

<details>
<summary><b>find()</b></summary>
<br>

```cpp
if (mp.find(2) != mp.end()) {
    cout << "Key found";
}
```

- Returns an iterator to the element if found.
- Returns `mp.end()` if the key does not exist.

</details>

<details>
<summary><b>count() and contains()</b></summary>
<br>

```cpp
if (mp.count(2)) {
    cout << "Key exists";
}
```

C++20:

```cpp
if (mp.contains(2)) {
    cout << "Key exists";
}
```

Since keys are unique, `count()` returns either `0` or `1`.

</details>

## 5. Removing Elements

<details>
<summary><b>erase() and clear()</b></summary>
<br>

```cpp
mp.erase(2);  // Remove key 2

mp.clear();   // Remove all elements
```

</details>

## 6. Size and Empty

<details>
<summary><b>size() and empty()</b></summary>
<br>

```cpp
cout << mp.size();

if (mp.empty()) {
    cout << "Map is empty";
}
```

- `size()` returns the number of key-value pairs.
- `empty()` checks whether the map contains any elements.

</details>

## 7. Traversing an Unordered Map

<details>
<summary><b>Range-Based Loop</b></summary>
<br>

```cpp
for (auto p : mp) {
    cout << p.first << " " << p.second << endl;
}
```

- `p.first` represents the key.
- `p.second` represents the value.

Use references to avoid copying:

```cpp
for (auto &p : mp) {
    cout << p.first << " " << p.second << endl;
}
```

</details>

## 8. Frequency Counting

<details>
<summary><b>Counting Element Frequencies</b></summary>
<br>

```cpp
vector<int> arr = {1, 2, 2, 3, 1, 2};

unordered_map<int, int> freq;

for (int num : arr) {
    freq[num]++;
}
```

Output frequencies:

```cpp
for (auto p : freq) {
    cout << p.first << " -> " << p.second << endl;
}
```

`freq[num]++` increases the frequency of a number. If the key does not exist, it is inserted with an initial value of `0`.

</details>

## 9. Important Notes

- Every key must be unique.
- Values can be duplicated.
- Elements are not stored in sorted order.
- `operator[]` inserts a missing key.
- `find()` does not insert a missing key.
- `at()` throws an exception for a missing key.
- Use `unordered_map` when fast average-case key lookup is useful.
- Avoid relying on traversal order.

## 10. Common Mistakes

<details>
<summary><b>Accessing a Missing Key</b></summary>
<br>

```cpp
if (mp.find(key) != mp.end()) {
    cout << mp[key];
}
```

Avoid using `mp[key]` just to check whether a key exists, because it can insert that key.

</details>

## 11. Complexity Cheat Sheet

| Operation | Average | Worst |
|---|---:|---:|
| Access / Insert `[]` | O(1) | O(n) |
| `insert()` / `emplace()` | O(1) | O(n) |
| `find()` | O(1) | O(n) |
| `count()` / `contains()` | O(1) | O(n) |
| `erase(key)` | O(1) | O(n) |
| `size()` / `empty()` | O(1) | O(1) |
| Traversal | O(n) | O(n) |
