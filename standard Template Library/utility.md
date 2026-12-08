
# C++ Utility (`std::utility`)

The `std::utility` header provides commonly used helper components such as `pair`, `make_pair`, `swap`, and `move`. These are useful for storing related values and performing common operations.

## 1. Pair Declaration

<details>
<summary><b>Creating a Pair</b></summary>
<br>

```cpp
#include <utility>

pair<int, string> p = {1, "Mustafa"};
```

A pair stores two values, which can have different data types.

</details>

## 2. Accessing Pair Elements

<details>
<summary><b>first and second</b></summary>
<br>

```cpp
cout << p.first;   // First value
cout << p.second;  // Second value
```

- `first` accesses the first element.
- `second` accesses the second element.

</details>

## 3. make_pair()

<details>
<summary><b>Creating a Pair Automatically</b></summary>
<br>

```cpp
auto p = make_pair(10, "Hello");
```

Creates a pair while automatically deducing its data types.

</details>

## 4. swap()

<details>
<summary><b>Swapping Values</b></summary>
<br>

```cpp
int a = 10, b = 20;

swap(a, b);
```

Swaps the values of two variables.

</details>

## 5. Pair Comparison

<details>
<summary><b>Comparing Pairs</b></summary>
<br>

```cpp
pair<int, int> a = {1, 5};
pair<int, int> b = {1, 10};

if (a < b) {
    cout << "a is smaller";
}
```

Pairs are compared lexicographically:

1. First elements are compared.
2. If they are equal, second elements are compared.

</details>

## 6. std::move()

<details>
<summary><b>Moving Values</b></summary>
<br>

```cpp
string a = "Hello";

string b = move(a);
```

`move()` allows an object to be treated as an rvalue, enabling move operations when supported by its type.

</details>

## 7. Important Notes

- `pair` stores exactly two values.
- Use `.first` and `.second` to access pair elements.
- `make_pair()` automatically deduces data types.
- `swap()` exchanges two values.
- `move()` does not move anything by itself; it enables move semantics.
- `tuple` and `make_tuple()` belong to `<tuple>`, not `<utility>`.

## 8. Complexity Cheat Sheet

| Operation | Complexity |
|---|---|
| Pair creation | O(1) |
| Access first / second | O(1) |
| Pair comparison | O(1) |
| swap | Depends on type |
| move | O(1) for the operation itself |
