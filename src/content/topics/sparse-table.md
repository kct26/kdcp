---
title: Sparse Table
summary: O(1) range minimum on a static array.
---

`sp[k][i]` = minimum of $a_i, \ldots, a_{i + 2^k - 1}$ (a block of length $2^k$). Build it with

$$
sp[k][i] = \min\big(sp[k-1][i],\ sp[k-1][i + 2^{k-1}]\big)
$$

For a query from $l$ to $r$, let $k = \lfloor \log_2 (r - l + 1) \rfloor$. The block of length $2^k$ starting at $l$ and the block of length $2^k$ ending at $r$ cover the range. They may overlap, which is fine for **idempotent** operations (min, max, gcd, AND, OR), giving $O(1)$ per query.

No updates allowed. For sums, use prefix sums instead.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Sparse {
    vector<vector<int>> sp;
    Sparse(const vector<int>& a) {
        int n = a.size(), K = __lg(n) + 1;
        sp.assign(K, a);
        for (int k = 1; k < K; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                sp[k][i] = min(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
    }
    int query(int l, int r) {          // inclusive
        int k = __lg(r - l + 1);
        return min(sp[k][l], sp[k][r - (1 << k) + 1]);
    }
};
```

## Problems
- [Static Range Minimum Queries](https://cses.fi/problemset/task/1647) Easy
- [Pair of Numbers](https://codeforces.com/problemset/problem/359/D) Medium
- [Company Queries I](https://cses.fi/problemset/task/1687) Medium
