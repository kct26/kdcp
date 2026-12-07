---
title: SOS DP (Sum over Subsets)
summary: For every mask, add up f over all its submasks in O(n · 2ⁿ) time.
---

We want, for every mask,

$$
F[\mathit{mask}] = \sum_{\mathit{sub} \subseteq \mathit{mask}} f[\mathit{sub}]
$$

Doing it naively over all submasks costs $O(3^n)$. SOS DP handles **one bit at a time**: after processing bit $i$, `F[mask]` includes the submasks that differ from `mask` only in bits $0, \ldots, i$. That is $O(n \cdot 2^n)$ in total.

Swap the direction to sum over **supermasks**. Undo it (Möbius transform) by subtracting instead of adding.

Typical questions: "for each $x$, how many $y$ have `x & y == y`?", "how many have `x & y == 0`?" (query the complement), "how many have `x | y == x`?".

```cpp
#include <bits/stdc++.h>
using namespace std;

// Bit Problem: for each x count y with x|y=x, x&y=x, and x&y≠0
int main() {
    const int B = 20;
    int n; cin >> n;
    vector<int> a(n), sub(1 << B, 0), sup(1 << B, 0);
    for (auto& x : a) cin >> x, sub[x]++, sup[x]++;
    for (int i = 0; i < B; i++)
        for (int m = 0; m < (1 << B); m++) {
            if (m >> i & 1) sub[m] += sub[m ^ (1 << i)];   // submasks
            else            sup[m] += sup[m ^ (1 << i)];   // supermasks
        }
    int full = (1 << B) - 1;
    for (int x : a)
        cout << sub[x] << ' ' << sup[x] << ' ' << n - sub[full ^ x] << '\n';
}
```

## Problems
- [Bit Problem](https://cses.fi/problemset/task/1654) Medium
- [Compatible Numbers](https://codeforces.com/problemset/problem/165/E) Medium
- [Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) Hard
