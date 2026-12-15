---
title: Convex Hull Trick & Li Chao Tree
summary: Speed up a DP whose transition takes the minimum of many linear functions.
---

Some DPs have a transition like $dp[i] = \min_j \big(dp[j] + b_j \cdot a_i\big)$. Checking every $j$ is $O(n^2)$. But for a fixed $j$, the value is a **line** in $a_i$: slope $b_j$, intercept $dp[j]$. So the question is "which of these lines is lowest at $x = a_i$?". The **convex hull trick** and the **Li Chao tree** answer it in $O(1)$ amortized or $O(\log C)$.

## How it works

Draw all the lines; their lowest points form a broken line called the **lower envelope**. Each line is the lowest on at most one interval of $x$, and some lines are never the lowest and can be thrown away.

```array
x: 0 1 2 3 4 5
2x: 0 2 4 6 8 10
x+1: 1 2 3 4 5 6
7-x: 7 6 5 4 3 2
min: 0 2 3 4 3 2
hl 1:0 2:2 3:4 3:5 4:0 4:2 4:4 4:5
cap Three lines and their minimum (last row). Going right, the best line is $2x$, then $x + 1$, then $7 - x$: the slopes decrease along the envelope.
```

## Steps

### Rewrite the DP as lines
Expand the transition and split it into a part that depends only on $j$ (slope and intercept) and a part that depends only on $i$ (the query point $x$, and terms added after the minimum).

### Monotone hull with a deque
If lines are added in order of **decreasing** slope and queries come with **increasing** $x$, keep the useful lines in a deque. Before adding a line, pop lines from the back that the new line and the line before them make useless. Before a query, pop lines from the front that are no longer the lowest. **Complexity:** $O(1)$ amortized per operation.

### Li Chao tree
When slopes or queries come in any order, use a Li Chao tree: a segment tree over the $x$ range where each node keeps one line. Inserting a line goes down one path, keeping the better line at the node and pushing the worse one into the half where it may still win. A query takes the minimum over the lines on one root-to-leaf path. **Complexity:** $O(\log C)$ for a range of $C$ values of $x$.

```cpp
struct Line {
    long long k, m;
    long long at(long long x) const { return k * x + m; }
};
struct LiChao {   // minimum over x in [lo, hi]
    vector<Line> t;
    vector<bool> has;
    int lo, hi;
    LiChao(int lo, int hi) : t(4 * (hi - lo + 1)), has(4 * (hi - lo + 1), false), lo(lo), hi(hi) {}
    void add(Line ln, int x, int l, int r) {
        if (!has[x]) { t[x] = ln; has[x] = true; return; }
        int m = (l + r) / 2;
        bool leftBetter = ln.at(l) < t[x].at(l), midBetter = ln.at(m) < t[x].at(m);
        if (midBetter) swap(t[x], ln);   // keep the line that wins in the middle
        if (l == r) return;
        if (leftBetter != midBetter) add(ln, 2 * x, l, m);   // the loser can still win on the left
        else add(ln, 2 * x + 1, m + 1, r);                   // or on the right
    }
    long long query(long long q, int x, int l, int r) {
        if (!has[x]) return LLONG_MAX;
        long long res = t[x].at(q);
        if (l == r) return res;
        int m = (l + r) / 2;
        return min(res, q <= m ? query(q, 2 * x, l, m) : query(q, 2 * x + 1, m + 1, r));
    }
};
LiChao lc(0, 10);
for (Line ln : {Line{2, 0}, Line{1, 1}, Line{-1, 7}}) lc.add(ln, 1, 0, 10);
cout << lc.query(0, 1, 0, 10) << ' ' << lc.query(3, 1, 0, 10) << ' ' << lc.query(5, 1, 0, 10) << '\n';   // 0 4 2
```

## Example: Frog 3
**Problem.** $n$ stones with strictly increasing heights $h_i$. A frog on stone $i$ may jump to any stone $j > i$, paying $(h_j - h_i)^2 + C$. Find the cheapest way from stone $1$ to stone $n$.

**Idea.** $dp[i] = \min_{j < i} \big(dp[j] + (h_i - h_j)^2\big) + C$. Expanding the square gives $h_i^2 + C + \min_j \big(-2h_j \cdot h_i + dp[j] + h_j^2\big)$: lines with slope $-2h_j$ and intercept $dp[j] + h_j^2$, queried at $x = h_i$. Heights increase, so slopes are added in decreasing order and queries increase: the monotone deque works. $O(n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long k, m;
    long long at(long long x) const { return k * x + m; }
};

// is line b useless, given lines a and c around it? (slopes a.k > b.k > c.k)
bool useless(const Line& a, const Line& b, const Line& c) {
    return (__int128)(c.m - a.m) * (a.k - b.k) <= (__int128)(b.m - a.m) * (a.k - c.k);
}

int main() {
    int n;
    long long C;
    cin >> n >> C;
    vector<long long> h(n);
    for (auto& x : h) cin >> x;
    deque<Line> hull;
    long long dp = 0;   // dp of stone 0
    hull.push_back({-2 * h[0], dp + h[0] * h[0]});
    for (int i = 1; i < n; i++) {
        while (hull.size() >= 2 && hull[1].at(h[i]) <= hull[0].at(h[i])) hull.pop_front();
        dp = hull[0].at(h[i]) + h[i] * h[i] + C;
        Line ln = {-2 * h[i], dp + h[i] * h[i]};
        while (hull.size() >= 2 && useless(hull[hull.size() - 2], hull.back(), ln)) hull.pop_back();
        hull.push_back(ln);
    }
    cout << dp << '\n';
}
```

## Example: Monster Game II
**Problem.** You must beat monster $n$; on the way you may beat any of monsters $1, \ldots, n - 1$, in order. Monster $i$ has strength $s_i$ and, once beaten, sets your skill factor to $f_i$. Beating a monster takes (strength) $\times$ (current skill factor) time, and your starting factor is $x$. Minimize the total time.

**Idea.** $dp[i] = \min_j \big(dp[j] + s_i \cdot f_j\big)$ over earlier beaten monsters $j$ (and the start, with $dp = 0$ and factor $x$). Each $j$ is a line with slope $f_j$ and intercept $dp[j]$, queried at $x = s_i$. Here neither the slopes nor the queries are sorted, so use a Li Chao tree over $s \in [1, 10^6]$. $O(n \log C)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long k, m;
    long long at(long long x) const { return k * x + m; }
};

const int C = 1000000;
vector<Line> t(4 * C + 4);
vector<bool> has(4 * C + 4, false);

void add(Line ln, int x, int l, int r) {
    if (!has[x]) { t[x] = ln; has[x] = true; return; }
    int m = (l + r) / 2;
    bool leftBetter = ln.at(l) < t[x].at(l), midBetter = ln.at(m) < t[x].at(m);
    if (midBetter) swap(t[x], ln);
    if (l == r) return;
    if (leftBetter != midBetter) add(ln, 2 * x, l, m);
    else add(ln, 2 * x + 1, m + 1, r);
}

long long query(long long q, int x, int l, int r) {
    if (!has[x]) return LLONG_MAX;
    long long res = t[x].at(q);
    if (l == r) return res;
    int m = (l + r) / 2;
    return min(res, q <= m ? query(q, 2 * x, l, m) : query(q, 2 * x + 1, m + 1, r));
}

int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<long long> s(n), f(n);
    for (auto& v : s) cin >> v;
    for (auto& v : f) cin >> v;
    add({x, 0}, 1, 1, C);   // the start: factor x, time 0
    long long dp = 0;
    for (int i = 0; i < n; i++) {
        dp = query(s[i], 1, 1, C);
        add({f[i], dp}, 1, 1, C);
    }
    cout << dp << '\n';
}
```

## Common mistakes
- Adding lines to the monotone deque in the wrong slope order, or using it with unsorted queries; use a Li Chao tree then.
- Overflow in the "useless line" test: the products reach about $10^{24}$, so use `__int128` or `long double`.
- Mixing up minimum and maximum: for a maximum, negate everything or flip the comparisons.
- A Li Chao tree over a range that does not contain all query points.

## Problems
- [Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) Medium
- [Monster Game I](https://cses.fi/problemset/task/2084) Medium
- [Monster Game II](https://cses.fi/problemset/task/2085) Medium
- [Kalila and Dimna in the Logging Industry](https://codeforces.com/problemset/problem/319/C) Hard
- [Product Sum](https://codeforces.com/problemset/problem/631/E) Hard
