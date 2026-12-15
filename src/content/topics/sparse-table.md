---
title: Sparse Table
summary: Range minimum on an array that never changes, in O(1) per query.
---

A **sparse table** answers range minimum (or maximum, or gcd) queries in $O(1)$ each, after $O(n \log n)$ preparation. The array must not change. It is the simplest tool when there are many queries and no updates.

## How it works

Precompute the minimum of every block whose length is a power of two: `sp[k][i]` is the minimum of $a_i, \ldots, a_{i + 2^k - 1}$. A block of length $2^k$ is two blocks of length $2^{k-1}$:

$$
sp[k][i] = \min\big(sp[k-1][i],\ sp[k-1][i + 2^{k-1}]\big)
$$

For a query $[l, r]$, take the largest $k$ with $2^k \le r - l + 1$. The block of length $2^k$ starting at $l$ and the one ending at $r$ cover the whole range. They may overlap, but taking a minimum twice does not matter. Operations with this property are called **idempotent**: $\min$, $\max$, $\gcd$, AND, OR (but not $+$).

```array
index 0
k=0: 4 6 2 1 5 9 8 7
k=1: 4 2 1 1 5 8 7 .
k=2: 1 1 1 1 5 . . .
hl 2:2 2:4
cap The query $[2, 7]$ has length $6$, so $k = 2$: the blocks $[2, 5]$ and $[4, 7]$ overlap but cover it. The answer is $\min(1, 5) = 1$.
```

## Operations

### `build`
Row $0$ is the array; each next row is built from the previous one. **Complexity:** $O(n \log n)$ time and memory.

### `query(l, r)`
With $k = \lfloor \log_2 (r - l + 1) \rfloor$ (`__lg` in GCC), return $\min(sp[k][l], sp[k][r - 2^k + 1])$. **Complexity:** $O(1)$.

```cpp
vector<int> a = {4, 6, 2, 1, 5, 9, 8, 7};
int n = a.size(), K = __lg(n) + 1;
vector<vector<int>> sp(K, a);
for (int k = 1; k < K; k++)
    for (int i = 0; i + (1 << k) <= n; i++)
        sp[k][i] = min(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
auto query = [&](int l, int r) {   // inclusive
    int k = __lg(r - l + 1);
    return min(sp[k][l], sp[k][r - (1 << k) + 1]);
};
cout << query(2, 7) << ' ' << query(4, 7) << ' ' << query(5, 5) << '\n';   // 1 5 9
```

## Example: Static Range Minimum Queries
**Problem.** An array of $n \le 2 \cdot 10^5$ numbers and $q \le 2 \cdot 10^5$ queries: print the minimum of $a_a, \ldots, a_b$.

**Idea.** No updates, many queries: build the sparse table once, then answer each query in $O(1)$. Positions in the input start at $1$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    int K = __lg(n) + 1;
    vector<vector<int>> sp(K, vector<int>(n));
    for (int& x : sp[0]) cin >> x;
    for (int k = 1; k < K; k++)
        for (int i = 0; i + (1 << k) <= n; i++)
            sp[k][i] = min(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, r--;
        int k = __lg(r - l + 1);
        cout << min(sp[k][l], sp[k][r - (1 << k) + 1]) << '\n';
    }
}
```

## Example: Pair of Numbers
**Problem.** For an array of $n \le 3 \cdot 10^5$ numbers, find the longest segments $[l, r]$ that contain some $a_j$ dividing every element of the segment. Print how many such longest segments there are, $r - l$, and all their $l$.

**Idea.** Some $a_j$ divides the whole segment exactly when the segment's $\gcd$ equals its minimum. Both are idempotent, so build two sparse tables and check any segment in $O(1)$. If a length works, every shorter length also works (drop an end that is not $a_j$), so binary search the length, then list all starting points of that length. $O(n \log n)$.

```array
index 1
a: 4 6 9 3 6
range 1 4 gcd = min = 3
cap The segment $6, 9, 3, 6$ has $\gcd = 3 = \min$, so $3$ divides all of it: $r - l = 3$, starting at $l = 2$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int n, K;
vector<vector<int>> mn, gc;

bool good(int l, int len) {   // the segment [l, l + len - 1]
    int r = l + len - 1, k = __lg(len);
    int m = min(mn[k][l], mn[k][r - (1 << k) + 1]);
    int g = __gcd(gc[k][l], gc[k][r - (1 << k) + 1]);
    return m == g;
}

bool anyGood(int len) {
    for (int l = 0; l + len <= n; l++)
        if (good(l, len)) return true;
    return false;
}

int main() {
    cin >> n;
    K = __lg(n) + 1;
    mn.assign(K, vector<int>(n));
    for (int& x : mn[0]) cin >> x;
    gc = mn;
    for (int k = 1; k < K; k++)
        for (int i = 0; i + (1 << k) <= n; i++) {
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][i + (1 << (k - 1))]);
            gc[k][i] = __gcd(gc[k - 1][i], gc[k - 1][i + (1 << (k - 1))]);
        }
    int lo = 1, hi = n;   // length 1 always works
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (anyGood(mid)) lo = mid;
        else hi = mid - 1;
    }
    vector<int> starts;
    for (int l = 0; l + lo <= n; l++)
        if (good(l, lo)) starts.push_back(l + 1);
    cout << starts.size() << ' ' << lo - 1 << '\n';
    for (int l : starts) cout << l << ' ';
    cout << '\n';
}
```

## Common mistakes
- Using a sparse table for sums: the two blocks overlap and the middle is counted twice. Use prefix sums.
- Using it on an array that changes: every update would need $O(n \log n)$ rebuilding. Use a segment tree.
- Computing $k$ with floating point `log2`; use `__lg`, which works on integers.
- Allocating `sp` as $n \times n$ instead of $(\log n + 1) \times n$.

## Problems
- [Static Range Minimum Queries](https://cses.fi/problemset/task/1647) Easy
- [Pair of Numbers](https://codeforces.com/problemset/problem/359/D) Medium
- [Company Queries I](https://cses.fi/problemset/task/1687) Medium
