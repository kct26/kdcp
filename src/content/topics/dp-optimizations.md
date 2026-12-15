---
title: DP: Speeding Up Transitions
summary: When each DP state loops over a range, answer that range with prefix sums, a deque or a tree.
---

Sometimes the number of states is fine, but each transition loops over many earlier states, giving $O(n^2)$ or worse. If that loop asks a simple question about a range (a sum, a minimum, a maximum), a data structure can answer it in $O(1)$ or $O(\log n)$ instead.

## How it works

Look at the inner loop of the transition and ask what it computes:

| The transition needs | Use | Cost per state |
| --- | --- | --- |
| the sum of `dp[j]` over a range of `j` | prefix sums | $O(1)$ |
| the min or max over a sliding window | monotonic deque | $O(1)$ amortized |
| the min or max over `j` with a condition on another value | segment tree or Fenwick tree | $O(\log n)$ |
| the last compatible earlier item | sorting and binary search | $O(\log n)$ |

```array
index 0
prev: 1 1 1 1 0 .
pre: 0 1 2 3 4 4
range 1 3 sum = pre[4] - pre[1]
cap The sum of `prev[1..3]` is `pre[4] - pre[1] = 3`, in one step instead of a loop.
```

## Steps

### Prefix sums over the previous row
If `dp[i][j]` adds up `dp[i-1][k]` for a range of `k`, build prefix sums of row `i - 1` once; then each `dp[i][j]` is one subtraction. **Complexity:** $O(\text{states})$.

```cpp
// ways to give k candies to children, child i gets 0..a[i]
const long long MOD = 1000000007;
vector<int> a = {1, 2, 3};
int k = 4;
vector<long long> dp(k + 1, 0);
dp[0] = 1;
for (int lim : a) {
    vector<long long> pre(k + 2, 0), nd(k + 1);
    for (int j = 0; j <= k; j++) pre[j + 1] = (pre[j] + dp[j]) % MOD;
    for (int j = 0; j <= k; j++)   // nd[j] = dp[j - lim] + ... + dp[j]
        nd[j] = (pre[j + 1] - pre[max(0, j - lim)] + MOD) % MOD;
    dp = nd;
}
cout << dp[k] << '\n';   // 5
```

### Monotonic deque over a window
If `dp[i]` needs the min of `dp[j]` for `j` in `[i - k, i - 1]`, keep a deque of candidates like the sliding window minimum. **Complexity:** $O(n)$.

### Data structure over values
If `dp[i]` needs the max of `dp[j]` over earlier `j` with `h[j] < h[i]`, store `dp[j]` at position `h[j]` in a max segment tree or Fenwick tree and query the prefix below `h[i]`. **Complexity:** $O(n \log n)$.

### Binary search for the last compatible item
After sorting by end time, the last item that ends before item `i` starts is found with `lower_bound`. **Complexity:** $O(n \log n)$.

## Example: Candies
**Problem.** Share $k$ candies among $n$ children so that child $i$ gets between $0$ and $a_i$ candies, and none is left. Count the ways modulo $10^9 + 7$, for $n \le 100$, $k \le 10^5$.

**Idea.** `dp[i][j]` = ways to give $j$ candies to the first $i$ children. Child $i$ gets $c$ from $0$ to $a_i$, so `dp[i][j]` is the sum of `dp[i-1][j-c]`: a range sum of the previous row. With prefix sums every state is $O(1)$, so the total is $O(n \cdot k)$ instead of $O(n \cdot k^2)$. This is exactly the snippet above.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n, k;
    cin >> n >> k;
    vector<long long> dp(k + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        vector<long long> pre(k + 2, 0), nd(k + 1);
        for (int j = 0; j <= k; j++) pre[j + 1] = (pre[j] + dp[j]) % MOD;
        for (int j = 0; j <= k; j++) nd[j] = (pre[j + 1] - pre[max(0, j - a)] + MOD) % MOD;
        dp = nd;
    }
    cout << dp[k] << '\n';
}
```

## Example: Projects
**Problem.** There are $n$ projects; project $i$ runs from day $a_i$ to day $b_i$ and pays $p_i$. You can work on one project per day. Maximize the total pay.

**Idea.** Sort projects by end day. `dp[i]` = the best pay using only the first $i$ projects. Either skip project $i$ (`dp[i-1]`), or take it and add the best for the projects that end **before** it starts: if $j$ of them end before $a_i$, that is `dp[j]`. Find $j$ with `lower_bound` on the sorted end days. $O(n \log n)$.

```array
project: 1 2 3
start: 2 3 6
end: 4 6 8
pay: 4 6 8
hl 0 2
cap Sorted by end: taking project $3$ adds $8$ to the best for projects ending before day $6$, which is project $1$: $4 + 8 = 12$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<array<long long, 3>> p(n);   // (end, start, pay)
    for (auto& [b, a, w] : p) cin >> a >> b >> w;
    sort(p.begin(), p.end());
    vector<long long> ends(n), dp(n + 1, 0);
    for (int i = 0; i < n; i++) ends[i] = p[i][0];
    for (int i = 0; i < n; i++) {
        int j = lower_bound(ends.begin(), ends.end(), p[i][1]) - ends.begin();   // projects ending before the start
        dp[i + 1] = max(dp[i], dp[j] + p[i][2]);
    }
    cout << dp[n] << '\n';
}
```

## Common mistakes
- Prefix sums with modulo: `pre[r] - pre[l]` can be negative; add `MOD` before taking `% MOD`.
- Off-by-one in the window: check the exact range of `j` on a tiny example.
- Using `upper_bound` where the problem needs "ends strictly before" (or the other way round).
- Rebuilding the prefix sums inside the inner loop, which brings back the slow loop.

## Problems
- [Candies](https://atcoder.jp/contests/dp/tasks/dp_m) Medium
- [Projects](https://cses.fi/problemset/task/1140) Medium
- [Flowers](https://atcoder.jp/contests/dp/tasks/dp_q) Medium
- [Increasing Subsequence II](https://cses.fi/problemset/task/1748) Hard
- [Intervals](https://atcoder.jp/contests/dp/tasks/dp_w) Hard
