---
title: Divide & Conquer Optimization
summary: Speed up a layered DP when the best split point never moves left.
---

Problems like "split the array into $k$ groups with the smallest total cost" lead to a layered DP:

$$
dp[g][i] = \min_{j < i} \big(dp[g-1][j] + \mathrm{cost}(j + 1, i)\big).
$$

Computing it directly takes $O(kn^2)$. If the best $j$ for each $i$, called $\mathit{opt}(i)$, never decreases as $i$ grows, **divide and conquer optimization** computes each layer in $O(n \log n)$.

## How it works

Compute the middle $i = \mathit{mid}$ of the range first, by trying every allowed $j$. Its best split $\mathit{opt}(\mathit{mid})$ then limits the rest: every $i < \mathit{mid}$ has its optimum at most $\mathit{opt}(\mathit{mid})$, and every $i > \mathit{mid}$ at least $\mathit{opt}(\mathit{mid})$. Recurse on both halves with these smaller ranges. Each level of the recursion tries $O(n)$ values of $j$ in total, and there are $\log n$ levels.

```array
index 2
i: 2 3 4 5 6
dp: 5 18 52 117 221
opt: 1 2 3 3 4
hl 2:2
cap Two groups for $1, 2, \ldots, 6$ with cost (group sum)$^2$: the best split points never decrease. Once $\mathit{opt}(4) = 3$ is known, $i = 2, 3$ only try $j \le 3$ and $i = 5, 6$ only try $j \ge 3$.
```

The condition holds for most "nice" costs, for example when the cost satisfies the quadrangle inequality $\mathrm{cost}(a, c) + \mathrm{cost}(b, d) \le \mathrm{cost}(a, d) + \mathrm{cost}(b, c)$ for $a \le b \le c \le d$. In contests, you usually check it by intuition or by comparing with the slow DP on random tests.

## Steps

### Layered DP
Layer $g$ is computed only from layer $g - 1$, so keep two arrays `prev` and `cur`.

### `compute(l, r, optl, optr)`
Find `cur[i]` for all $i$ in $[l, r]$, knowing their optima are in $[\mathit{optl}, \mathit{optr}]$: take $\mathit{mid}$, try $j$ from $\mathit{optl}$ to $\min(\mathit{mid} - 1, \mathit{optr})$, then recurse on $[l, \mathit{mid} - 1]$ with $[\mathit{optl}, \mathit{best}]$ and on $[\mathit{mid} + 1, r]$ with $[\mathit{best}, \mathit{optr}]$. **Complexity:** $O(n \log n)$ per layer, $O(kn \log n)$ in total.

```cpp
// split 1..6 into 3 groups, cost = (group sum)^2; D&C answer vs. the slow DP
vector<long long> a = {1, 2, 3, 4, 5, 6};
int n = a.size(), K = 3;
vector<long long> pre(n + 1, 0);
for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
auto cost = [&](int j, int i) { return (pre[i] - pre[j]) * (pre[i] - pre[j]); };   // elements j+1..i
const long long INF = LLONG_MAX / 4;
vector<long long> prev(n + 1), cur(n + 1);
for (int i = 0; i <= n; i++) prev[i] = cost(0, i);   // one group
function<void(int, int, int, int)> compute = [&](int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) / 2, best = optl;
    cur[mid] = INF;
    for (int j = optl; j <= min(mid - 1, optr); j++)
        if (prev[j] + cost(j, mid) < cur[mid]) cur[mid] = prev[j] + cost(j, mid), best = j;
    compute(l, mid - 1, optl, best);
    compute(mid + 1, r, best, optr);
};
for (int g = 2; g <= K; g++) {
    compute(1, n, 0, n - 1);
    prev = cur;
}
vector<long long> slow(n + 1);
for (int i = 0; i <= n; i++) slow[i] = cost(0, i);
for (int g = 2; g <= K; g++) {
    vector<long long> nxt(n + 1, INF);
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i; j++) nxt[i] = min(nxt[i], slow[j] + cost(j, i));
    slow = nxt;
}
cout << prev[n] << ' ' << slow[n] << '\n';   // 153 153
```

## Example: Ciel and Gondolas
**Problem.** $n \le 4000$ people stand in a queue and get into $k \le 800$ gondolas in order: the first gondola takes some first people, the next one the next people, and so on (every gondola gets at least one person). $u_{ij}$ is how much persons $i$ and $j$ dislike each other. Minimize the total dislike over all pairs in the same gondola.

**Idea.** `cost(j + 1, i)` = the sum of $u$ over pairs inside the group $j + 1, \ldots, i$, which is half the sum of the square block of the matrix: with 2D prefix sums it is $O(1)$. Splitting a group further never increases the dislike, which makes the optimum monotone. Layered DP with divide and conquer: $O(kn \log n)$. The input has $16 \cdot 10^6$ digits, so read it with `getchar`.

```cpp
#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<vector<int>> P;   // 2D prefix sums of u
vector<long long> prv, cur;

long long cost(int j, int i) {   // people j+1..i
    return (P[i][i] - P[j][i] - P[i][j] + P[j][j]) / 2;
}

void compute(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) / 2, best = optl;
    cur[mid] = LLONG_MAX;
    for (int j = optl; j <= min(mid - 1, optr); j++) {
        long long v = prv[j] + cost(j, mid);
        if (v < cur[mid]) cur[mid] = v, best = j;
    }
    compute(l, mid - 1, optl, best);
    compute(mid + 1, r, best, optr);
}

int readDigit() {
    int c = getchar();
    while (c < '0' || c > '9') c = getchar();
    return c - '0';
}

int main() {
    if (scanf("%d %d", &n, &k) != 2) return 0;
    P.assign(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) P[i][j] = readDigit() + P[i - 1][j] + P[i][j - 1] - P[i - 1][j - 1];
    prv.assign(n + 1, LLONG_MAX / 4);
    cur.assign(n + 1, LLONG_MAX / 4);
    for (int i = 1; i <= n; i++) prv[i] = cost(0, i);   // one gondola
    for (int g = 2; g <= k; g++) {
        fill(cur.begin(), cur.end(), LLONG_MAX / 4);
        compute(g, n, g - 1, n - 1);   // g gondolas need at least g people
        prv = cur;
    }
    printf("%lld\n", prv[n]);
}
```

## Example: Yet Another Minimization Problem
**Problem.** Split an array of $n \le 10^5$ numbers into $k \le 20$ non-empty consecutive parts. The cost of a part is the number of pairs of equal elements in it. Minimize the total cost.

**Idea.** The same layered DP, but `cost(j + 1, i)` cannot be precomputed. Keep a window with counts of each value, like Mo's algorithm: moving an end by one changes the cost by the count of that value. Inside `compute`, the window moves only $O(n \log n)$ steps per layer in total, because the ranges shrink as the recursion goes down. $O(kn \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<int> a, cnt;
vector<long long> prv, cur;
int wl = 1, wr = 0;   // the window a[wl..wr], empty at first
long long wcost = 0;

long long cost(int l, int r) {   // equal pairs in a[l..r]
    while (wr < r) wcost += cnt[a[++wr]]++;
    while (wl > l) wcost += cnt[a[--wl]]++;
    while (wr > r) wcost -= --cnt[a[wr--]];
    while (wl < l) wcost -= --cnt[a[wl++]];
    return wcost;
}

void compute(int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) / 2, best = optl;
    cur[mid] = LLONG_MAX;
    for (int j = optl; j <= min(mid - 1, optr); j++) {
        long long v = prv[j] + cost(j + 1, mid);
        if (v < cur[mid]) cur[mid] = v, best = j;
    }
    compute(l, mid - 1, optl, best);
    compute(mid + 1, r, best, optr);
}

int main() {
    scanf("%d %d", &n, &k);
    a.assign(n + 1, 0);
    cnt.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    prv.assign(n + 1, 0);
    cur.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) prv[i] = cost(1, i);   // one part
    for (int g = 2; g <= k; g++) {
        compute(g, n, g - 1, n - 1);
        prv = cur;
    }
    printf("%lld\n", prv[n]);
}
```

## Common mistakes
- Using it without checking that the optimum is monotone: compare with the slow DP on small random tests.
- Letting $j$ go up to $\mathit{mid}$ instead of $\mathit{mid} - 1$, which allows an empty group.
- Forgetting that layer $g$ needs at least $g$ elements: start `compute` at $l = g$.
- Recomputing an expensive cost from scratch for every pair instead of using prefix sums or a moving window.

## Problems
- [Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E) Hard
- [Yet Another Minimization Problem](https://codeforces.com/problemset/problem/868/F) Hard
- [Array Division](https://cses.fi/problemset/task/1085) Easy
