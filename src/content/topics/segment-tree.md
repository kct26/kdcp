---
title: Segment Tree
summary: Change one element and ask about any range, both in O(log n).
---

A **segment tree** answers range questions (sum, minimum, gcd, …) on an array that keeps changing. Prefix sums answer range sums in $O(1)$ but need $O(n)$ to rebuild after one change; a segment tree does both a change and a query in $O(\log n)$.

## How it works

Each node stores the answer for one segment of the array: the root covers everything, its two children cover the two halves, and so on down to single elements. Any range is the union of at most about $2 \log_2 n$ nodes, so a query adds up only those. Changing one element only changes the nodes on its path to the root.

```tree
(42 (13 (10 (4) (6)) (3 (2) (1))) (29 (14 (5) (9)) (15 (8) (7))))
hl 6 3 14
cap Sums for $a = [4, 6, 2, 1, 5, 9, 8, 7]$. The range from index $1$ to $5$ is covered by three nodes (green): $6 + 3 + 14 = 23$.
```

The operation must be **associative**, like $+$, $\min$ or $\gcd$, so that segments can be combined in any grouping. Nodes can also store several values, for example everything needed for the maximum subarray sum.

## Operations

### `build`
Store the array in the leaves `t[n..2n-1]`, then fill each parent from its two children, from the bottom up. Node `i` has children `2i` and `2i + 1`. **Complexity:** $O(n)$.

```cpp
vector<long long> a = {4, 6, 2, 1, 5, 9, 8, 7};
int n = a.size();
vector<long long> t(2 * n);
for (int i = 0; i < n; i++) t[n + i] = a[i];                  // leaves
for (int i = n - 1; i >= 1; i--) t[i] = t[2 * i] + t[2 * i + 1];
cout << t[1] << '\n';   // 42: the root holds the whole sum
```

### `update(i, v)`
Set the leaf, then walk up and recompute each parent. **Complexity:** $O(\log n)$.

```cpp
vector<long long> a = {4, 6, 2, 1, 5, 9, 8, 7};
int n = a.size();
vector<long long> t(2 * n);
for (int i = 0; i < n; i++) t[n + i] = a[i];
for (int i = n - 1; i >= 1; i--) t[i] = t[2 * i] + t[2 * i + 1];
auto update = [&](int i, long long v) {
    for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1];   // i ^ 1 is the sibling
};
update(2, 10);          // a[2] = 10: the nodes 3, 13 and 42 change
cout << t[1] << '\n';   // 50
```

### `query(l, r)`
Sum of the half-open range $[l, r)$. Start at the two leaves and move both ends up; when the left end is a right child (odd), its node is fully inside, so take it and step right; same for the right end. **Complexity:** $O(\log n)$.

```cpp
vector<long long> a = {4, 6, 2, 1, 5, 9, 8, 7};
int n = a.size();
vector<long long> t(2 * n);
for (int i = 0; i < n; i++) t[n + i] = a[i];
for (int i = n - 1; i >= 1; i--) t[i] = t[2 * i] + t[2 * i + 1];
auto query = [&](int l, int r) {   // [l, r)
    long long res = 0;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
        if (l & 1) res += t[l++];
        if (r & 1) res += t[--r];
    }
    return res;
};
cout << query(1, 6) << ' ' << query(0, 8) << '\n';   // 23 42
```

### `min`, `max`, `gcd`
Replace `+` by `min`, `max` or `gcd` (and the starting `res` by the matching neutral value: `LLONG_MAX` for min, $0$ for max of non-negative values or gcd). The code above combines nodes out of order, so it needs a **commutative** operation; for operations where order matters, see the Subarray Sum Queries example.

## Example: Dynamic Range Sum Queries
**Problem.** An array of $n$ numbers and $q$ queries: set $a_k = u$, or print the sum of $a_a, \ldots, a_b$ (positions from $1$). $n, q \le 2 \cdot 10^5$.

**Idea.** Exactly the three operations above, with positions moved to start at $0$ and the query range made half-open: $[a - 1, b)$. $O((n + q) \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> t(2 * n);
    for (int i = 0; i < n; i++) cin >> t[n + i];
    for (int i = n - 1; i >= 1; i--) t[i] = t[2 * i] + t[2 * i + 1];
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            long long u;
            cin >> k >> u;
            int i = k - 1 + n;
            for (t[i] = u; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1];
        } else {
            int l, r;
            cin >> l >> r;
            long long res = 0;
            for (l += n - 1, r += n; l < r; l >>= 1, r >>= 1) {
                if (l & 1) res += t[l++];
                if (r & 1) res += t[--r];
            }
            cout << res << '\n';
        }
    }
}
```

## Example: Subarray Sum Queries
**Problem.** An array of $n$ numbers gets $m$ updates $a_k = x$. After each update, print the largest sum of a subarray (the empty subarray, with sum $0$, is allowed).

**Idea.** Store four values per node: the total `sum`, the best prefix `pre`, the best suffix `suf`, and the best subarray `best`. Two halves $L$ and $R$ combine as: the best subarray is inside $L$, inside $R$, or crosses the middle (`L.suf + R.pre`). This combine depends on order, so use a tree whose size is a power of two and read the answer from the root, where the order is always right. Padding leaves are all zeros, which is the empty subarray.

```array
a: 1 6 -3 5 -1
range 0 3 best = 9
cap The best subarray of $[1, 6, -3, 5, -1]$ is $1 + 6 - 3 + 5 = 9$. It crosses the middle, so the root takes it from (left suffix) + (right prefix).
```

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum, pre, suf, best;
};

Node combine(const Node& L, const Node& R) {
    return {L.sum + R.sum, max(L.pre, L.sum + R.pre), max(R.suf, R.sum + L.suf),
            max({L.best, R.best, L.suf + R.pre})};
}

Node leaf(long long x) {
    long long g = max(x, 0LL);
    return {x, g, g, g};
}

int main() {
    int n, m;
    cin >> n >> m;
    int size = 1;
    while (size < n) size *= 2;
    vector<Node> t(2 * size, {0, 0, 0, 0});
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        t[size + i] = leaf(x);
    }
    for (int i = size - 1; i >= 1; i--) t[i] = combine(t[2 * i], t[2 * i + 1]);
    while (m--) {
        int k;
        long long x;
        cin >> k >> x;
        int i = size + k - 1;
        t[i] = leaf(x);
        for (i >>= 1; i >= 1; i >>= 1) t[i] = combine(t[2 * i], t[2 * i + 1]);   // left child first
        cout << t[1].best << '\n';
    }
}
```

## Common mistakes
- Mixing up closed and half-open ranges: the code above uses $[l, r)$.
- Using the bottom-up query with an operation that is not commutative; use a power-of-two size and combine in order, or a recursive tree.
- The wrong neutral value: `0` is wrong for `min`.
- Arrays of size `2 * n` with a recursive tree, which needs `4 * n`.

## Problems
- [Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648) Easy
- [Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649) Easy
- [Xenia and Bit Operations](https://codeforces.com/problemset/problem/339/D) Easy
- [Hotel Queries](https://cses.fi/problemset/task/1143) Medium
- [Subarray Sum Queries](https://cses.fi/problemset/task/1190) Medium
- [Sereja and Brackets](https://codeforces.com/problemset/problem/380/C) Medium
