---
title: Bitmask DP
summary: DP over subsets, stored as bitmasks, when n is at most about 20.
---

When a problem needs to remember **which** of $n$ items are already used, store that set as a bitmask: bit $i$ is $1$ if item $i$ is used. A DP over all $2^n$ masks then fits in time and memory for $n \le 20$ (about $10^6$ masks). Typical uses: assigning people to tasks, visiting every city once, splitting items into groups.

## How it works

A set of items $\{0, 2, 3\}$ out of $5$ is the binary number $01101 = 13$. Removing an item from a set always gives a smaller number, so looping masks from $0$ upward handles every subset before the sets that contain it.

```array
index 0
item: 0 1 2 3 4
bit: 1 0 1 1 0
hl 1:0 1:2 1:3
cap The set $\{0, 2, 3\}$ as a mask: bit $i$ belongs to item $i$, so the mask is $2^0 + 2^2 + 2^3 = 13$.
```

## Steps

### Masks as sets
Test, add and remove items with bit operations; `__builtin_popcount` gives the size. **Complexity:** $O(1)$ each.

```cpp
int mask = 13;                                    // {0, 2, 3}
cout << __builtin_popcount(mask) << ' ';          // 3
cout << (mask >> 2 & 1) << ' ';                   // 1: item 2 is in the set
cout << (mask | 1 << 1) << ' ';                   // 15: add item 1
cout << (mask & ~(1 << 3)) << '\n';               // 5: remove item 3
```

### DP over masks
`dp[mask]` describes a state where exactly the items of `mask` are used. Go through masks in increasing order and push each state to `mask | 1 << i` for every unused item $i$. **Complexity:** $O(2^n \cdot n)$.

### Remember the last item
For paths (visit every city once), the next step depends on where you are, so use `dp[mask][v]`: the best way to visit exactly `mask`, ending at $v$. **Complexity:** $O(2^n \cdot n^2)$.

```cpp
// shortest round trip from city 0 through all 4 cities
vector<vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
int n = 4, FULL = (1 << n) - 1;
vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX / 2));
dp[1][0] = 0;   // only city 0 visited, standing at 0
for (int mask = 1; mask <= FULL; mask++)
    for (int v = 0; v < n; v++) {
        if (!(mask >> v & 1) || dp[mask][v] >= INT_MAX / 2) continue;
        for (int u = 0; u < n; u++)
            if (!(mask >> u & 1)) dp[mask | 1 << u][u] = min(dp[mask | 1 << u][u], dp[mask][v] + d[v][u]);
    }
int best = INT_MAX;
for (int v = 1; v < n; v++) best = min(best, dp[FULL][v] + d[v][0]);
cout << best << '\n';   // 80: 0 -> 1 -> 3 -> 2 -> 0
```

### Loop over submasks
`for (int s = m; s > 0; s = (s - 1) & m)` visits every non-empty submask of `m` in decreasing order. Doing this for every `m` costs $O(3^n)$ in total, fine for $n \le 15$ or so.

```cpp
int m = 13;
for (int s = m; s > 0; s = (s - 1) & m) cout << s << ' ';   // 13 12 9 8 5 4 1
```

## Example: Matching
**Problem.** $n \le 21$ men and $n$ women; $a_{i,j} = 1$ if man $i$ and woman $j$ are compatible. Count the ways to form $n$ compatible couples, modulo $10^9 + 7$.

**Idea.** Pair the men in order. `dp[mask]` = the number of ways to pair the first $k$ men with exactly the women in `mask`, where $k$ = popcount(`mask`). The next man is number $k$; try each compatible woman not in `mask`. The answer is `dp[full]`. $O(2^n \cdot n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1000000007;
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(n));
    for (auto& row : a)
        for (int& x : row) cin >> x;
    vector<int> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n) - 1; mask++) {
        if (dp[mask] == 0) continue;
        int man = __builtin_popcount(mask);
        for (int w = 0; w < n; w++)
            if (a[man][w] && !(mask >> w & 1)) {
                int next = mask | 1 << w;
                dp[next] = (dp[next] + dp[mask]) % MOD;
            }
    }
    cout << dp[(1 << n) - 1] << '\n';
}
```

## Example: Hamiltonian Flights
**Problem.** $n \le 20$ cities and $m$ one-way flights. Count the routes from city $1$ to city $n$ that visit every city exactly once, modulo $10^9 + 7$.

**Idea.** `dp[mask][v]` = the number of routes from city $1$ that visit exactly `mask` and end at $v$. Pull from the flights into $v$: add `dp[mask without v][u]` for every flight $u \to v$. Two shortcuts keep it fast: masks must contain city $1$, and city $n$ may only be the very last one. $O(2^n \cdot m)$.

```graph
node 1@0,0 2@1,0 3@1,1 4@2,0
edge 1>2 1>3 2>3 3>2 2>4 3>4
hl 1>2 2>3 3>4
cap Two routes visit all cities: $1 \to 2 \to 3 \to 4$ (green) and $1 \to 3 \to 2 \to 4$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
int dp[1 << 20][20];

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> into(n);   // flights into each city
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        into[b - 1].push_back(a - 1);
    }
    int FULL = (1 << n) - 1;
    dp[1][0] = 1;
    for (int mask = 3; mask <= FULL; mask += 2) {               // masks that contain city 0
        if ((mask >> (n - 1) & 1) && mask != FULL) continue;    // city n only at the end
        for (int v = 1; v < n; v++) {
            if (!(mask >> v & 1)) continue;
            int prev = mask ^ (1 << v);
            long long ways = 0;
            for (int u : into[v])
                if (prev >> u & 1) ways += dp[prev][u];
            dp[mask][v] = ways % MOD;
        }
    }
    cout << dp[FULL][n - 1] << '\n';
}
```

## Common mistakes
- Using bitmask DP for $n = 30$ or more: $2^{30}$ states do not fit.
- Mixing up the item numbers and the mask: item $i$ is the value `1 << i`, not `i`.
- Writing `1 << i` where the mask needs `long long` (for $i \ge 31$, use `1LL << i`).
- Forgetting operator precedence: `mask & 1 << i == 0` means `mask & ((1 << i) == 0)`; add parentheses.

## Problems
- [Matching](https://atcoder.jp/contests/dp/tasks/dp_o) Easy
- [Hamiltonian Flights](https://cses.fi/problemset/task/1690) Medium
- [Kefa and Dishes](https://codeforces.com/problemset/problem/580/D) Medium
- [Elevator Rides](https://cses.fi/problemset/task/1653) Medium
- [Grouping](https://atcoder.jp/contests/dp/tasks/dp_u) Hard
