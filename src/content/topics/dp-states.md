---
title: DP: Designing States
summary: Put exactly the information you need about the past into the state, and nothing more.
---

When a simple DP gives wrong answers, the state is usually missing something. Ask: **what do I need to know about the past to make the next choice correctly?** Add that to the state, but no more, because every extra dimension multiplies the number of states.

## How it works

Start from the smallest state, `dp[i]` = the best answer for the first $i$ elements. Then check whether the next choice depends on anything else: the last choice made, a count, a remainder. Each such piece becomes one more index.

```array
day: 1 2 3
a: 10 20 30
b: 40 50 60
c: 70 80 90
hl 3:0 2:1 3:2
cap Vacation: the best plan $c, b, c$ (green) never does the same activity two days in a row. `dp[i]` alone cannot check that, `dp[i][last]` can.
```

## Steps

### Remember the last choice
If a choice is forbidden or changes cost depending on the previous one, add the previous choice to the state: `dp[i][j]` = the best for the first `i` days if day `i` uses option `j`. **Complexity:** $O(n \cdot k^2)$ for $k$ options.

### Ordered or unordered counting
To count **ordered** ways (sequences), loop over the total outside and the last item inside. To count **unordered** ways (multisets), loop over the items outside: each item is then considered once, in a fixed order. **Complexity:** $O(n \cdot x)$ both.

```cpp
vector<int> coins = {2, 3, 5};
int x = 9;
const int MOD = 1000000007;
vector<long long> ordered(x + 1, 0), unordered(x + 1, 0);
ordered[0] = unordered[0] = 1;
for (int s = 1; s <= x; s++)                 // sums outside: sequences
    for (int c : coins)
        if (c <= s) ordered[s] = (ordered[s] + ordered[s - c]) % MOD;
for (int c : coins)                          // coins outside: combinations
    for (int s = c; s <= x; s++) unordered[s] = (unordered[s] + unordered[s - c]) % MOD;
cout << ordered[x] << ' ' << unordered[x] << '\n';   // 8 3
```

### Change what the value means
Sometimes a smarter state is smaller. For the **longest increasing subsequence**, keep `d[k]` = the smallest possible last element of an increasing subsequence of length `k + 1`. The array `d` is increasing, so each new value replaces the first `d[k]` that is $\ge$ it, found with `lower_bound`. **Complexity:** $O(n \log n)$.

```cpp
vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
vector<int> d;
for (int x : a) {
    auto it = lower_bound(d.begin(), d.end(), x);
    if (it == d.end()) d.push_back(x);
    else *it = x;
}
cout << d.size() << '\n';   // 4: for example 1 4 5 9
```

```array
a: 3 1 4 1 5 9 2 6
d: 1 2 5 6 . . . .
hl 1:0 1:1 1:2 1:3
cap After all values, $d = [1, 2, 5, 6]$: length $4$. ($d$ is not itself a subsequence; only its length matters.)
```

## Example: Vacation
**Problem.** For each of $n$ days you choose activity A, B or C, with happiness $a_i$, $b_i$ or $c_i$. You cannot do the same activity on two days in a row. Maximize the total happiness.

**Idea.** State: `dp[i][j]` = the most happiness over days $1 \ldots i$ if day $i$ uses activity $j$. Transition: `dp[i][j] = gain[i][j] + max(dp[i-1][k])` over $k \ne j$. Answer: the largest `dp[n][j]`. $O(9n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<array<long long, 3>> dp(n + 1, {0, 0, 0});
    for (int i = 1; i <= n; i++) {
        array<long long, 3> g;
        cin >> g[0] >> g[1] >> g[2];
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++)
                if (k != j) dp[i][j] = max(dp[i][j], dp[i - 1][k] + g[j]);
    }
    cout << max({dp[n][0], dp[n][1], dp[n][2]}) << '\n';
}
```

## Example: Array Description
**Problem.** An array of length $n$ has values from $1$ to $m$, and neighbours differ by at most $1$. Some values are known, the others are $0$. Count the ways to fill in the unknown values.

**Idea.** The next value only depends on the previous **value**, so that goes in the state: `dp[i][v]` = the number of ways to fill the first $i$ positions with $a_i = v$. Transition: `dp[i][v] = dp[i-1][v-1] + dp[i-1][v] + dp[i-1][v+1]`, but only for $v = a_i$ if $a_i$ is known. $O(n \cdot m)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1000000007;
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<long long> dp(m + 2, 0);
    for (int v = 1; v <= m; v++) dp[v] = (a[0] == 0 || a[0] == v);
    for (int i = 1; i < n; i++) {
        vector<long long> nd(m + 2, 0);
        for (int v = 1; v <= m; v++) {
            if (a[i] != 0 && a[i] != v) continue;
            nd[v] = (dp[v - 1] + dp[v] + dp[v + 1]) % MOD;
        }
        dp = nd;
    }
    long long ans = 0;
    for (int v = 1; v <= m; v++) ans = (ans + dp[v]) % MOD;
    cout << ans << '\n';
}
```

## Common mistakes
- A state that misses information, so two different situations share one value and the answer is wrong.
- A state with information you never use: it only makes the DP slower and bigger.
- Mixing up the loop order for ordered and unordered counting.
- Keeping the whole $n \times m$ table when only the previous row is needed: memory limit exceeded.

## Problems
- [Vacation](https://atcoder.jp/contests/dp/tasks/dp_c) Easy
- [Coin Combinations II](https://cses.fi/problemset/task/1636) Easy
- [Boredom](https://codeforces.com/problemset/problem/455/A) Easy
- [Increasing Subsequence](https://cses.fi/problemset/task/1145) Medium
- [Array Description](https://cses.fi/problemset/task/1746) Medium
- [Counting Towers](https://cses.fi/problemset/task/2413) Hard
