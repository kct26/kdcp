---
title: Two Pointers
summary: Move two indices forward only, turning O(n²) scans into O(n).
---

When a window $[l, r]$ that is valid stays valid after shrinking (or the condition is monotonic), advance $r$ and move $l$ forward only as needed. Each pointer moves at most $n$ times, so the total is $O(n)$.

Two flavours:

- **Sliding window**: both pointers move right (longest subarray with sum $\le k$).
- **Opposite ends**: on a sorted array, $l$ from the left, $r$ from the right (pair with given sum).

```cpp
#include <bits/stdc++.h>
using namespace std;

// Books: longest contiguous segment with total time ≤ t
int main() {
    int n; long long t; cin >> n >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long sum = 0; int best = 0;
    for (int l = 0, r = 0; r < n; r++) {
        sum += a[r];
        while (sum > t) sum -= a[l++];
        best = max(best, r - l + 1);
    }
    cout << best << '\n';
}
```

## Problems
- [Books](https://codeforces.com/problemset/problem/279/B) Easy
- [STPAR - Street Parade](https://www.spoj.com/problems/STPAR/) Easy
- [Credit](https://oj.vnoi.info/problem/olp_kc24_credit) Medium
- [MEX maximizing](https://codeforces.com/problemset/problem/1294/D) Medium
- [Sum of Two Values](https://cses.fi/problemset/task/1640) Easy
- [Subarray Sums I](https://cses.fi/problemset/task/1660) Easy
- [Playlist](https://cses.fi/problemset/task/1141) Medium
- [Hard Process](https://codeforces.com/problemset/problem/660/C) Medium
- [Sum of Three Values](https://cses.fi/problemset/task/1641) Medium
