---
title: Binary Search
summary: Search a sorted array in O(log n), or binary search on the answer.
---

If a sorted array, or any yes/no question about a number, changes from "no" to "yes" only once, you can find the change by halving the search range each time. $n$ candidates need only $\log_2 n$ checks: $30$ checks are enough for $10^9$ candidates.

## How it works

Keep a range that surely contains the answer. Look at the middle: depending on the result, the answer is in the left half or the right half, so throw the other half away. The range halves every step.

```array
index 0
a: 2 5 8 12 16 23 38 56
hl 4
dim 0 1 2 3
ptr 3 mid
ptr 7 hi
cap Searching for $16$: $a_3 = 12 < 16$, so the answer is right of position $3$; the left half is dropped.
```

The same idea works without an array. If `ok(x)` is "no" for small $x$ and "yes" from some point on, binary search finds the first "yes". This is **binary search on the answer**.

```array
x: 1 2 3 4 5 6 7 8
ok: no no no no yes yes yes yes
hl 1:4
cap A monotonic check: once it becomes yes it stays yes. Binary search finds the first yes, here $x = 5$.
```

## Steps

### `lower_bound` / `upper_bound`
On a sorted vector, `lower_bound(a.begin(), a.end(), x)` points to the first element $\ge x$ and `upper_bound` to the first element $> x$. Subtract `a.begin()` to get a position. **Complexity:** $O(\log n)$.

```cpp
vector<int> a = {2, 5, 8, 8, 12};
int i = lower_bound(a.begin(), a.end(), 8) - a.begin();   // 2
int j = upper_bound(a.begin(), a.end(), 8) - a.begin();   // 4
cout << i << ' ' << j << ' ' << j - i << '\n';            // 2 4 2: two copies of 8
```

### `binary_search`
Returns whether `x` is in the sorted range. **Complexity:** $O(\log n)$.

```cpp
vector<int> a = {2, 5, 8, 12};
cout << binary_search(a.begin(), a.end(), 8) << binary_search(a.begin(), a.end(), 9) << '\n';   // 10
```

### Binary search on the answer
Pick `lo` where `ok` is surely false and `hi` where it is surely true. While they are more than one apart, test the middle and move one end there. At the end `hi` is the first value where `ok` is true. **Complexity:** $O(\log(\text{range}) \cdot C)$, where $C$ is the cost of one `ok` call.

```cpp
// the smallest x with x * x >= 50
auto ok = [](long long x) { return x * x >= 50; };
long long lo = 0, hi = 50;          // ok(lo) is false, ok(hi) is true
while (hi - lo > 1) {
    long long mid = lo + (hi - lo) / 2;
    if (ok(mid)) hi = mid;
    else lo = mid;
}
cout << hi << '\n';   // 8
```

## Example: Factory Machines
**Problem.** There are $n$ machines; machine $i$ makes one product every $k_i$ seconds, and all machines work at the same time. How many seconds are needed to make $t$ products?

**Idea.** In $T$ seconds machine $i$ makes $\left\lfloor \dfrac{T}{k_i} \right\rfloor$ products, so `ok(T)` = "the total is at least $t$" can be checked in $O(n)$. More time never makes fewer products, so `ok` is monotonic: binary search on $T$. The answer is at most $t \cdot \min k_i \le 10^{18}$, so about $60$ checks. Stop adding once the total reaches $t$, or the sum can overflow.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> k(n);
    for (auto& x : k) cin >> x;
    auto ok = [&](long long T) {
        long long made = 0;
        for (long long x : k) {
            made += T / x;
            if (made >= t) return true;   // stop early: no overflow
        }
        return false;
    };
    long long lo = 0, hi = *min_element(k.begin(), k.end()) * t;   // ok(hi) is true
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid;
    }
    cout << hi << '\n';
}
```

## Example: Array Division
**Problem.** Split an array of $n$ positive numbers into $k$ contiguous parts so that the largest part sum is as small as possible.

**Idea.** Turn it around: for a limit $S$, can we split into at most $k$ parts with every sum $\le S$? Greedily extend the current part while it stays $\le S$, and start a new part when it would not. A bigger $S$ never needs more parts, so `ok(S)` is monotonic. Binary search on $S$ between the largest element and the total sum.

```array
a: 2 4 7 3 5
range 0 1 6
range 2 2 7
range 3 4 8
cap With $S = 8$ and $k = 3$: the greedy split is $[2, 4]$, $[7]$, $[3, 5]$. With $S = 7$ it needs $4$ parts, so the answer is $8$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    auto ok = [&](long long S) {
        int parts = 1;
        long long cur = 0;
        for (long long x : a) {
            if (x > S) return false;
            if (cur + x > S) parts++, cur = 0;
            cur += x;
        }
        return parts <= k;
    };
    long long lo = 0, hi = accumulate(a.begin(), a.end(), 0LL);   // ok(hi) is true
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid;
    }
    cout << hi << '\n';
}
```

## Common mistakes
- Binary searching on a check that is not monotonic: the answer can be wrong without any error.
- An infinite loop because `lo` or `hi` does not move. With `while (hi - lo > 1)` and `lo = mid` / `hi = mid` this cannot happen.
- `(lo + hi) / 2` overflowing for large values: write `lo + (hi - lo) / 2`.
- Choosing `hi` too small, so `ok(hi)` is false and the answer is outside the range.

## Problems
- [Factory Machines](https://cses.fi/problemset/task/1620) Easy
- [Hamburgers](https://codeforces.com/problemset/problem/371/C) Easy
- [Maximum Median](https://codeforces.com/problemset/problem/1201/C) Medium
- [Array Division](https://cses.fi/problemset/task/1085) Medium
- [Frodo and pillows](https://codeforces.com/problemset/problem/760/B) Medium
