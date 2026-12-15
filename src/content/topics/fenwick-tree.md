---
title: Fenwick Tree (BIT) & 2D BIT
summary: Prefix sums with point updates, both in O(log n), in a few lines of code.
---

A **Fenwick tree** (binary indexed tree, BIT) keeps prefix sums of an array that changes. Like a segment tree it does an update and a prefix query in $O(\log n)$, but it is a single array and a few lines of code. It works for operations that can be undone, like sum and XOR, so a range sum is `sum(r) - sum(l - 1)`.

## How it works

Positions start at $1$. Cell $t[i]$ stores the sum of a block of the array that **ends at $i$** and has length $\mathrm{lowbit}(i)$, the lowest set bit of $i$ (`i & -i`). A prefix $[1, i]$ splits into at most $\log_2 n$ such blocks: take $t[i]$, remove the lowest bit of $i$, repeat.

```array
index 1
i: 1 2 3 4 5 6 7 8
covers: 1 1-2 3 1-4 5 5-6 7 1-8
hl 1:6 1:5 1:3
cap The prefix $[1, 7]$ is $t[7] + t[6] + t[4]$: blocks $[7]$, $[5, 6]$ and $[1, 4]$, found by $7 \to 6 \to 4 \to 0$ (removing the lowest bit each time).
```

An update at position $i$ must change every block that contains $i$: $t[i]$, then $t[i + \mathrm{lowbit}(i)]$, and so on up to $n$.

## Operations

### `add(i, v)`
Add $v$ to position $i$: walk $i \to i + \mathrm{lowbit}(i)$ while $i \le n$. **Complexity:** $O(\log n)$.

### `sum(i)`
The sum of positions $1$ to $i$: walk $i \to i - \mathrm{lowbit}(i)$ while $i > 0$. **Complexity:** $O(\log n)$.

```cpp
int n = 8;
vector<long long> t(n + 1, 0);
auto add = [&](int i, long long v) { for (; i <= n; i += i & -i) t[i] += v; };
auto sum = [&](int i) { long long s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; };
vector<long long> a = {0, 5, 2, 6, 3, 1, 4, 8, 7};   // a[1..8]
for (int i = 1; i <= n; i++) add(i, a[i]);
cout << sum(7) << ' ' << sum(5) - sum(2) << '\n';   // 29 10: 6 + 3 + 1
add(3, 4);                                          // a[3] becomes 10
cout << sum(7) << '\n';                             // 33
```

### `sum(l, r)`
`sum(r) - sum(l - 1)`. **Complexity:** $O(\log n)$.

### `rangeAdd(l, r, v)`
Store the **differences** instead: to add $v$ to $[l, r]$, do `add(l, v)` and `add(r + 1, -v)`. The value at $i$ is then `sum(i)`. **Complexity:** $O(\log n)$ each.

```cpp
int n = 6;
vector<long long> t(n + 2, 0);
auto add = [&](int i, long long v) { for (; i <= n; i += i & -i) t[i] += v; };
auto sum = [&](int i) { long long s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; };
add(2, 5), add(5, -5);   // +5 on [2, 4]
add(3, 1), add(7, -1);   // +1 on [3, 6]; position 7 is past the end, so the loop does nothing
for (int i = 1; i <= n; i++) cout << sum(i) << ' ';   // 0 5 6 6 1 1
```

### `find(k)`
The smallest $i$ with `sum(i)` $\ge k$, when all values are non-negative. Instead of binary search with queries ($O(\log^2 n)$), go down the powers of two: jump forward by $2^j$ whenever the block there still sums to less than $k$. **Complexity:** $O(\log n)$.

```cpp
int n = 8;
vector<long long> t(n + 1, 0);
auto add = [&](int i, long long v) { for (; i <= n; i += i & -i) t[i] += v; };
for (int i = 1; i <= n; i++) add(i, 1);   // eight 1s
add(2, -1), add(5, -1);                   // positions 2 and 5 are removed
auto find = [&](long long k) {
    int pos = 0;
    for (int pw = 8; pw > 0; pw >>= 1)    // 8 is the largest power of two <= n
        if (pos + pw <= n && t[pos + pw] < k) {
            pos += pw;
            k -= t[pos];
        }
    return pos + 1;
};
cout << find(1) << ' ' << find(2) << ' ' << find(4) << '\n';   // 1 3 6
```

### `add(x, y, v)` in 2D
For a grid, nest the two loops: `add(x, y, v)` and `sum(x, y)` (the rectangle from $(1, 1)$ to $(x, y)$). A rectangle sum uses four prefix sums, as with 2D prefix sums. **Complexity:** $O(\log^2 n)$.

## Example: List Removals
**Problem.** A list of $n$ numbers; $n$ times, remove the element at position $p$ (counting the current list) and print it.

**Idea.** Keep a BIT with $1$ at each position still present. The element at current position $p$ is the original position $i$ with exactly $p$ ones up to it: `find(p)`. Print $a_i$, then `add(i, -1)`. $O(n \log n)$.

```array
index 1
a: 2 6 1 4 2
alive: 1 0 1 1 1
hl 1:2
cap After removing $6$, current position $2$ is original position $3$: the smallest $i$ with $2$ ones in $[1, i]$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int n, LOG = 1;
vector<int> t;

void add(int i, int v) {
    for (; i <= n; i += i & -i) t[i] += v;
}

int find(int k) {   // smallest i with sum(i) >= k
    int pos = 0;
    for (int pw = LOG; pw > 0; pw >>= 1)
        if (pos + pw <= n && t[pos + pw] < k) {
            pos += pw;
            k -= t[pos];
        }
    return pos + 1;
}

int main() {
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    while (LOG * 2 <= n) LOG *= 2;
    t.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) add(i, 1);
    for (int q = 0; q < n; q++) {
        int p;
        cin >> p;
        int i = find(p);
        cout << a[i] << ' ';
        add(i, -1);
    }
    cout << '\n';
}
```

## Example: Forest Queries II
**Problem.** An $n \times n$ grid ($n \le 1000$) of trees `*` and empty cells `.`. Queries: toggle cell $(y, x)$, or count the trees in a rectangle.

**Idea.** A 2D BIT holding $1$ for each tree. Toggling adds $+1$ or $-1$. A rectangle from $(y_1, x_1)$ to $(y_2, x_2)$ is
`S(y2, x2) - S(y1-1, x2) - S(y2, x1-1) + S(y1-1, x1-1)`. $O(\log^2 n)$ per query.

```cpp
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> t;

void add(int y, int x, int v) {
    for (int i = y; i <= n; i += i & -i)
        for (int j = x; j <= n; j += j & -j) t[i][j] += v;
}

int sum(int y, int x) {
    int s = 0;
    for (int i = y; i > 0; i -= i & -i)
        for (int j = x; j > 0; j -= j & -j) s += t[i][j];
    return s;
}

int main() {
    int q;
    cin >> n >> q;
    t.assign(n + 1, vector<int>(n + 1, 0));
    vector<string> g(n + 1);
    for (int y = 1; y <= n; y++) {
        cin >> g[y];
        g[y] = " " + g[y];   // 1-indexed columns
        for (int x = 1; x <= n; x++)
            if (g[y][x] == '*') add(y, x, 1);
    }
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int y, x;
            cin >> y >> x;
            add(y, x, g[y][x] == '*' ? -1 : 1);
            g[y][x] = (g[y][x] == '*') ? '.' : '*';
        } else {
            int y1, x1, y2, x2;
            cin >> y1 >> x1 >> y2 >> x2;
            cout << sum(y2, x2) - sum(y1 - 1, x2) - sum(y2, x1 - 1) + sum(y1 - 1, x1 - 1) << '\n';
        }
    }
}
```

## Common mistakes
- Using index $0$: `i & -i` is $0$ there, so `add(0, v)` loops forever. Positions start at $1$.
- Using a BIT for minimum with updates that can increase values; a BIT needs an operation that can be undone, so use a segment tree.
- Forgetting the `r + 1` part of a range update (or letting `r + 1` exceed the array size).
- Starting the `find` walk with a power of two larger than $n$ without the `pos + pw <= n` check.

## Problems
- [Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648) Easy
- [Fenwick Tree](https://open.kattis.com/problems/fenwick) Easy
- [List Removals](https://cses.fi/problemset/task/1749) Medium
- [Salary Queries](https://cses.fi/problemset/task/1144) Medium
- [Forest Queries II](https://cses.fi/problemset/task/1739) Medium
- [Enemy is weak](https://codeforces.com/problemset/problem/61/E) Medium
