---
title: Square Root Decomposition
summary: Cut the array into blocks of size √n, and Mo's algorithm for offline range queries.
---

**Square root decomposition** cuts an array into blocks of about $\sqrt{n}$ elements and keeps one summary per block. A range then consists of at most two partial blocks plus whole blocks in between, so a query costs $O(\sqrt{n})$. It is slower than a segment tree but much more flexible. **Mo's algorithm** uses the same idea to answer range queries offline, by reordering them so that a sliding window moves only $O((n + q)\sqrt{n})$ steps in total.

## How it works

With blocks of size $B$, a query $[l, r]$ touches at most $2B$ single elements at its ends and at most $\dfrac{n}{B}$ whole blocks. Choosing $B \approx \sqrt{n}$ makes both parts $O(\sqrt{n})$.

```array
index 0
a: 3 1 4 1 5 9 2 6 5
block: 8 8 8 15 15 15 13 13 13
range 1 7 query
hl 1 2 3 4 5 6 7
cap Blocks of size $3$ with their sums. The query $[1, 7]$ uses the elements $1, 4$, the whole middle block ($15$) and the elements $2, 6$: $5 + 15 + 8 = 28$.
```

## Steps

### Point update
Change the element and fix its block's summary. **Complexity:** $O(1)$ for a sum.

### Range query
Walk single elements until $l$ reaches a block start, jump whole blocks while a block fits, then walk single elements to $r$. **Complexity:** $O(\sqrt{n})$.

```cpp
vector<long long> a = {3, 1, 4, 1, 5, 9, 2, 6, 5};
int n = a.size(), B = 3;
vector<long long> block((n + B - 1) / B, 0);
for (int i = 0; i < n; i++) block[i / B] += a[i];
auto update = [&](int i, long long v) { block[i / B] += v - a[i]; a[i] = v; };
auto query = [&](int l, int r) {   // inclusive
    long long s = 0;
    while (l <= r && l % B != 0) s += a[l++];
    while (l + B - 1 <= r) s += block[l / B], l += B;
    while (l <= r) s += a[l++];
    return s;
};
cout << query(1, 7) << ' ';   // 28
update(4, 0);
cout << query(1, 7) << '\n';   // 23
```

### Mo's algorithm
For offline queries whose answer can be updated when the window grows or shrinks by one element: sort queries by the block of $l$, then by $r$. Move a window `[curL, curR]` from one query to the next, adding and removing one element at a time. Within a block $r$ only increases, and $l$ moves less than $B$ per query. **Complexity:** $O((n + q)\sqrt{n})$ calls to add/remove.

## Example: Distinct Values Queries
**Problem.** An array of $n \le 2 \cdot 10^5$ numbers and $q \le 2 \cdot 10^5$ queries: how many distinct values are in $[a, b]$?

**Idea.** Mo's algorithm with `cnt[v]` = how many times value $v$ is in the window, and `distinct` = how many values have `cnt > 0`. Adding an element raises `distinct` when its count goes $0 \to 1$; removing lowers it when the count goes $1 \to 0$. Compress values first so `cnt` is an array.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (int& x : a) x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();

    int B = max(1, (int)(n / sqrt(q)));
    vector<array<int, 3>> qs(q);   // (l, r, index)
    for (int i = 0; i < q; i++) {
        cin >> qs[i][0] >> qs[i][1];
        qs[i][0]--, qs[i][1]--;
        qs[i][2] = i;
    }
    sort(qs.begin(), qs.end(), [&](const array<int, 3>& x, const array<int, 3>& y) {
        if (x[0] / B != y[0] / B) return x[0] / B < y[0] / B;
        return x[1] < y[1];
    });
    vector<int> cnt(vals.size(), 0), answer(q);
    int distinct = 0, curL = 0, curR = -1;   // the window is empty
    auto add = [&](int i) { if (cnt[a[i]]++ == 0) distinct++; };
    auto remove = [&](int i) { if (--cnt[a[i]] == 0) distinct--; };
    for (auto [l, r, idx] : qs) {
        while (curR < r) add(++curR);
        while (curL > l) add(--curL);
        while (curR > r) remove(curR--);
        while (curL < l) remove(curL++);
        answer[idx] = distinct;
    }
    for (int x : answer) cout << x << '\n';
}
```

## Example: Powerful array
**Problem.** For each query $[l, r]$, let $K_s$ be how many times $s$ occurs in $a_l, \ldots, a_r$. Print the sum of $K_s^2 \cdot s$ over all values $s$.

**Idea.** Mo's algorithm again. When the count of $s$ goes from $c$ to $c + 1$, the term changes from $c^2 s$ to $(c+1)^2 s$, a change of $(2c + 1) \cdot s$. Removing is the reverse. Values are at most $10^6$, so `cnt` is a plain array. Use `long long` for the answer.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    int B = max(1, (int)(n / sqrt(q)));
    vector<array<int, 3>> qs(q);
    for (int i = 0; i < q; i++) {
        scanf("%d %d", &qs[i][0], &qs[i][1]);
        qs[i][0]--, qs[i][1]--;
        qs[i][2] = i;
    }
    sort(qs.begin(), qs.end(), [&](const array<int, 3>& x, const array<int, 3>& y) {
        if (x[0] / B != y[0] / B) return x[0] / B < y[0] / B;
        return x[1] < y[1];
    });
    vector<long long> cnt(1000001, 0), answer(q);
    long long power = 0;
    int curL = 0, curR = -1;
    auto add = [&](int i) { long long s = a[i]; power += (2 * cnt[s] + 1) * s; cnt[s]++; };
    auto remove = [&](int i) { long long s = a[i]; cnt[s]--; power -= (2 * cnt[s] + 1) * s; };
    for (auto [l, r, idx] : qs) {
        while (curR < r) add(++curR);
        while (curL > l) add(--curL);
        while (curR > r) remove(curR--);
        while (curL < l) remove(curL++);
        answer[idx] = power;
    }
    for (long long x : answer) printf("%lld\n", x);
}
```

## Common mistakes
- Shrinking the window before growing it in Mo's algorithm: the window can become "negative" and counts go wrong. Grow first, then shrink.
- A block size of $1$ or $n$ by accident (for example when $q = 0$, or with integer division to $0$).
- Using Mo's algorithm when there are updates; it needs all queries known in advance and a static array.
- Slow input with `cin` for $2 \cdot 10^5$ queries without `ios::sync_with_stdio(false)`.

## Problems
- [Distinct Values Queries](https://cses.fi/problemset/task/1734) Medium
- [Powerful array](https://codeforces.com/problemset/problem/86/D) Medium
- [Holes](https://codeforces.com/problemset/problem/13/E) Hard
