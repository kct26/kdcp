---
title: Complexity, Vector & Sorting
summary: Estimate the running time before you code, then lean on vector and sort.
---

Before writing code, check that your idea is fast enough. Then use `vector` to store data and `sort` to put it in order; sorting is the first step of many greedy, two pointers and binary search solutions.

## How it works

A judge runs roughly **$10^8$ simple operations per second**. Count how many steps your idea takes for the largest input, write it with big-O (drop constants and smaller terms), and compare with this number. The constraints usually tell you which complexity the problem expects:

| $n \le$ | Fast enough |
| --- | --- |
| $10$ | $O(n!)$ |
| $20$ | $O(2^n \cdot n)$ |
| $500$ | $O(n^3)$ |
| $5000$ | $O(n^2)$ |
| $10^6$ | $O(n \log n)$ |
| $10^9$ and more | $O(\log n)$ or $O(1)$ |

For example, two nested loops over $n = 2 \cdot 10^5$ elements take $4 \cdot 10^{10}$ steps: about 400 seconds, far too slow. Sorting the same array takes about $2 \cdot 10^5 \cdot 18 \approx 3.6 \cdot 10^6$ steps: a few milliseconds.

### Counting with two loops
The simplest way to count pairs is to try them all. To count the pairs $(i, j)$ with $a_i = b_j$, an outer loop goes over $a$, an inner loop over $b$, and every equal pair adds $1$. That is $n \cdot m$ comparisons: fine for $n, m \le 5000$, far too slow for $2 \cdot 10^5$ (the `map` lesson counts the same pairs in $O((n + m) \log n)$).

```array
b: 2 2
1: . .
2: ✓ ✓
2: ✓ ✓
hl 2:0 2:1 3:0 3:1
cap $a = [1, 2, 2]$ (rows) and $b = [2, 2]$ (columns). The two loops check all $3 \cdot 2 = 6$ cells; $4$ of them are equal pairs.
```

```cpp
vector<int> a = {3, 1}, b = {1, 3, 3};
int ans = 0;
for (int i = 0; i < (int)a.size(); i++)
    for (int j = 0; j < (int)b.size(); j++)
        if (a[i] == b[j]) ans++;
cout << ans << '\n';   // 3: a[0] with b[1] and b[2], a[1] with b[0]
```

## Operations

### `vector<int> a(n)`
Creates a dynamic array of `n` zeros. `vector<int> a(n, x)` fills it with `x` instead. **Complexity:** $O(n)$.

```cpp
vector<int> a(5);         // 0 0 0 0 0
vector<int> b(3, 7);      // 7 7 7
vector<vector<int>> g(2, vector<int>(3, 1));   // a 2 x 3 grid of 1s
cout << a.size() << ' ' << g[1][2] << '\n';    // 5 1
```

### `a[i]`
Reads or changes the element at index `i` (from `0` to `a.size() - 1`). **Complexity:** $O(1)$.

```cpp
vector<int> a = {4, 1, 6};
a[1] = 9;
cout << a[0] + a[1] << '\n';   // 13
```

### `a.push_back(x)` / `a.pop_back()`
Adds `x` at the end, or removes the last element. **Complexity:** $O(1)$ on average.

```cpp
vector<int> a;
a.push_back(3);
a.push_back(5);
a.pop_back();
cout << a.size() << ' ' << a.back() << '\n';   // 1 3
```

### `a.insert(it, x)` / `a.erase(it)`
Inserts or removes an element in the middle. Every element after it has to move. **Complexity:** $O(n)$.

```cpp
vector<int> a = {1, 2, 4};
a.insert(a.begin() + 2, 3);   // 1 2 3 4
a.erase(a.begin());           // 2 3 4
for (int x : a) cout << x << ' ';
```

### `sort(a.begin(), a.end())`
Sorts in increasing order. Pairs are compared by `first`, then by `second`. **Complexity:** $O(n \log n)$.

```cpp
vector<int> a = {5, 2, 8, 2};
sort(a.begin(), a.end());                  // 2 2 5 8
sort(a.begin(), a.end(), greater<int>());  // 8 5 2 2
vector<pair<int, int>> p = {{2, 9}, {1, 5}, {2, 3}};
sort(p.begin(), p.end());                  // (1,5) (2,3) (2,9)
```

### `sort` with a comparator
Pass a function that returns `true` when `x` must come **before** `y`. It must be a strict order: for equal elements it returns `false`. **Complexity:** $O(n \log n)$.

```cpp
// sort by value from large to small, equal values by index from small to large
vector<pair<int, int>> a = {{5, 0}, {7, 1}, {5, 2}};   // (value, index)
sort(a.begin(), a.end(), [](const pair<int, int>& x, const pair<int, int>& y) {
    if (x.first != y.first) return x.first > y.first;
    return x.second < y.second;
});
for (auto [v, i] : a) cout << v << ',' << i << ' ';   // 7,1 5,0 5,2
```

### `unique` + `erase`
On a **sorted** vector, `unique` moves one copy of each value to the front and returns where the copies end; `erase` cuts off the rest. **Complexity:** $O(n)$.

```array
before: 1 1 2 3 3 3
after: 1 2 3 . . .
hl 0:0 0:2 0:3 1:0 1:1 1:2
cap `unique` keeps the first copy of each value (green). Everything after it is erased.
```

```cpp
vector<int> v = {3, 1, 3, 2, 1};
sort(v.begin(), v.end());                      // 1 1 2 3 3
v.erase(unique(v.begin(), v.end()), v.end());  // 1 2 3
cout << v.size() << '\n';                      // 3
```

### `pre[i] = pre[i - 1] + a[i]`
**Prefix sums.** `pre[i]` is the sum of the first $i$ elements, with `pre[0] = 0`. Then the sum of $a_l + \cdots + a_r$ is `pre[r] - pre[l - 1]`: all of the first $r$ elements minus the first $l - 1$. Building takes $O(n)$ once; each range sum is then $O(1)$ instead of $O(n)$, so $q$ questions cost $O(n + q)$ instead of $O(nq)$. **Complexity:** $O(n)$ to build, $O(1)$ per query.

```array
index 1
a: 2 5 -3 8 -2 6 0 0 1 -9
pre: 2 7 4 12 10 16 16 16 17 8
hl 0:2 0:3 0:4 0:5 0:6
hl2 1:1 1:6
cap $a_3 + \cdots + a_7 = \mathit{pre}_7 - \mathit{pre}_2 = 16 - 7 = 9$.
```

```cpp
vector<long long> a = {0, 2, 5, -3, 8, -2, 6, 0, 0, 1, -9};   // 1-based: a[0] is unused
int n = 10;
vector<long long> pre(n + 1, 0);
for (int i = 1; i <= n; i++) pre[i] = pre[i - 1] + a[i];
cout << pre[7] - pre[2] << ' ' << pre[5] - pre[0] << '\n';   // 9 10
```

### `lower_bound(v.begin(), v.end(), x)`
**Coordinate compression.** When only the **order** of the values matters but they are huge (up to $10^{18}$), replace each value by its rank. Sort a copy, remove duplicates, and the rank of $x$ is its position in the copy, found by binary search. **Complexity:** $O(n \log n)$.

```cpp
vector<long long> a = {-512, 8215, 1000000, 15, -7, 1000000000000000000LL, 1587827812512597LL};
vector<long long> v = a;
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
for (long long x : a) cout << lower_bound(v.begin(), v.end(), x) - v.begin() + 1 << ' ';
// 1 4 5 3 2 7 6
```

### `reverse`, `min_element`, `max_element`, `accumulate`
Reverse a range, find the smallest or largest element, or add up a range. Use `0LL` as the start of `accumulate` so the sum is a `long long`. **Complexity:** $O(n)$.

```cpp
vector<int> a = {4, 9, 2};
reverse(a.begin(), a.end());                            // 2 9 4
cout << *min_element(a.begin(), a.end()) << ' '         // 2
     << *max_element(a.begin(), a.end()) << ' '         // 9
     << accumulate(a.begin(), a.end(), 0LL) << '\n';    // 15
```

## Example: Distinct Numbers
**Problem.** Count how many different values there are among $n \le 2 \cdot 10^5$ integers.

**Idea.** Comparing every pair is $O(n^2)$, about $4 \cdot 10^{10}$ steps: too slow. After sorting, equal values sit next to each other, so a value is new exactly when it differs from the one before it. Sorting costs $O(n \log n)$ and the scan $O(n)$.

```array
sorted: 2 2 3 3 3 5
hl 0 2 5
cap After sorting, count the positions where the value changes: $3$ different values.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    sort(a.begin(), a.end());
    int distinct = 0;
    for (int i = 0; i < n; i++)
        if (i == 0 || a[i] != a[i - 1]) distinct++;
    cout << distinct << '\n';
}
```

## Example: Stick Lengths
**Problem.** There are $n$ sticks with lengths $p_1, \ldots, p_n$. Changing a length by $1$ costs $1$. Make all sticks the same length with the smallest total cost.

**Idea.** If the common length is $x$, the cost is $\sum |p_i - x|$. Moving $x$ one step to the right makes the cost go up by the number of sticks at or left of $x$ and down by the number to its right, so the best $x$ has as many sticks on each side: the **median**. Sort, take the middle element, add up the distances. Use `long long`: the cost can reach $2 \cdot 10^5 \cdot 10^9$.

```array
p: 1 2 3 7 9
hl 2
ptr 2 median
cap Making every stick length $3$ costs $2 + 1 + 0 + 4 + 6 = 13$, the minimum.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> p(n);
    for (auto& x : p) cin >> x;
    sort(p.begin(), p.end());
    long long median = p[n / 2], cost = 0;
    for (long long x : p) cost += abs(x - median);
    cout << cost << '\n';
}
```

## Common mistakes
- Using `int` for sums: $2 \cdot 10^5$ values up to $10^9$ need `long long`.
- A comparator that returns `true` for equal elements (`>=` or `<=`): `sort` can crash. Use `>` or `<`.
- Calling `unique` on an unsorted vector: it only removes copies that sit next to each other.
- Many `insert` or `erase` calls in the middle of a big vector: each costs $O(n)$.

## Problems
- [Vanya and Fence](https://codeforces.com/problemset/problem/677/A) Easy
- [Fashion in Berland](https://codeforces.com/problemset/problem/691/A) Easy
- [Easy Problem](https://codeforces.com/problemset/problem/2044/A) Easy
- [Odd Divisor](https://codeforces.com/problemset/problem/1475/A) Easy
- [Coin Piles](https://cses.fi/problemset/task/1754) Medium
- [Alice in the Digital World](https://open.kattis.com/problems/alicedigital) Medium
- [Distinct Numbers](https://cses.fi/problemset/task/1621) Easy
- [Apartments](https://cses.fi/problemset/task/1084) Easy
- [Ferris Wheel](https://cses.fi/problemset/task/1090) Easy
- [Stick Lengths](https://cses.fi/problemset/task/1074) Easy
- [Restaurant Customers](https://cses.fi/problemset/task/1619) Medium
- [Tasks and Deadlines](https://cses.fi/problemset/task/1630) Medium
- [Missing Number](https://cses.fi/problemset/task/1083) Easy
- [Repetitions](https://cses.fi/problemset/task/1069) Easy
