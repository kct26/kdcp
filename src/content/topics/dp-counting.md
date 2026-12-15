---
title: DP + Combinatorics
summary: Count arrangements by mixing DP over states with binomial coefficients.
---

Many counting problems need both tools: a DP over states, and a closed formula for the parts that are simple. Grid paths are the standard example. A DP over all cells counts paths on small grids, and the formula $\binom{r + c}{r}$ counts paths with no obstacles at once, so a DP over only the obstacles handles huge grids.

## How it works

On a grid where you may only move right or down, the number of ways to reach a cell is the number of ways to reach the cell above plus the cell to the left. Blocked cells get $0$.

```array
1 1 1 1
1 0 1 2
1 1 2 0
0 1 3 3
hl2 1:1 2:3 3:0
hl 3:3
cap Number of paths from the top-left corner to each cell; red cells are traps. The answer in the corner is $3$.
```

Without any obstacles, a path from $(r_1, c_1)$ to $(r_2, c_2)$ is a sequence of $r_2 - r_1$ down moves and $c_2 - c_1$ right moves in some order, so there are $\binom{(r_2 - r_1) + (c_2 - c_1)}{r_2 - r_1}$ paths.

## Steps

### Grid DP
`dp[r][c] = dp[r-1][c] + dp[r][c-1]`, and `0` on a blocked cell. **Complexity:** $O(H \cdot W)$.

### Paths by formula
With factorials precomputed, the number of paths between two cells is one binomial coefficient. **Complexity:** $O(1)$.

```cpp
// paths in a 3 x 4 grid from the top-left to the bottom-right corner: C(2 + 3, 2)
long long ways = 1;
for (int i = 1; i <= 2; i++) ways = ways * (3 + i) / i;   // C(5, 2) step by step
cout << ways << '\n';   // 10
```

### Subtract the bad paths
Sort the obstacles so that every obstacle comes after the ones that can be on a path to it. Let `dp[i]` = paths from the start to obstacle $i$ that touch **no earlier obstacle**. All paths to $i$, minus those whose first obstacle is some $j$:

$$
dp[i] = \binom{r_i + c_i - 2}{r_i - 1} - \sum_{j} dp[j] \cdot \binom{(r_i - r_j) + (c_i - c_j)}{r_i - r_j}
$$

Add the target as a last "obstacle"; its `dp` is the answer. **Complexity:** $O(k^2)$ for $k$ obstacles.

## Example: Grid Paths
**Problem.** An $n \times n$ grid ($n \le 1000$) has traps `*`. Count the paths from the top-left to the bottom-right corner moving only right or down, modulo $10^9 + 7$.

**Idea.** The grid is small enough for the cell DP: $10^6$ cells, $O(1)$ each. If the start itself is a trap, the answer is $0$. The diagram above is this DP on a $4 \times 4$ example.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n;
    cin >> n;
    vector<string> g(n);
    for (auto& row : g) cin >> row;
    vector<vector<long long>> dp(n, vector<long long>(n, 0));
    dp[0][0] = (g[0][0] == '.');
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
            if (g[r][c] == '*') { dp[r][c] = 0; continue; }
            if (r > 0) dp[r][c] += dp[r - 1][c];
            if (c > 0) dp[r][c] += dp[r][c - 1];
            dp[r][c] %= MOD;
        }
    cout << dp[n - 1][n - 1] << '\n';
}
```

## Example: Grid 2
**Problem.** An $H \times W$ grid with $H, W \le 10^5$ has $N \le 3000$ walls. Count the right/down paths from $(1, 1)$ to $(H, W)$, modulo $10^9 + 7$.

**Idea.** The grid has $10^{10}$ cells, too many for the cell DP, but there are only $3000$ walls. Use the subtraction formula: sort the walls by row, then column (a wall can only lie on a path to walls after it), add $(H, W)$ as the last one, and compute `dp[i]` in $O(N^2)$ with factorials up to $H + W$.

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
vector<long long> f, invf;

long long power(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return f[n] * invf[k] % MOD * invf[n - k] % MOD;
}

int main() {
    int H, W, n;
    cin >> H >> W >> n;
    int N = H + W;
    f.resize(N + 1);
    invf.resize(N + 1);
    f[0] = 1;
    for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
    invf[N] = power(f[N], MOD - 2);
    for (int i = N; i > 0; i--) invf[i - 1] = invf[i] * i % MOD;

    vector<pair<int, int>> wall(n);
    for (auto& [r, c] : wall) cin >> r >> c;
    sort(wall.begin(), wall.end());
    wall.push_back({H, W});   // the target is the last "wall"
    vector<long long> dp(n + 1);
    for (int i = 0; i <= n; i++) {
        auto [r, c] = wall[i];
        dp[i] = C(r + c - 2, r - 1);   // all paths from (1, 1)
        for (int j = 0; j < i; j++) {
            auto [rj, cj] = wall[j];
            if (rj <= r && cj <= c)    // paths whose first wall is j
                dp[i] = (dp[i] - dp[j] * C((r - rj) + (c - cj), r - rj) % MOD + MOD) % MOD;
        }
    }
    cout << dp[n] << '\n';
}
```

## Common mistakes
- Not sorting the obstacles, so `dp[j]` is used before it is final.
- Forgetting `+ MOD` after a subtraction under the modulo.
- Factorials not large enough: the formula needs $\binom{H + W - 2}{\cdot}$.
- Counting a path through a trap: in the cell DP, set blocked cells to $0$ before using them.

## Problems
- [Grid Paths](https://cses.fi/problemset/task/1638) Easy
- [Grid 2](https://atcoder.jp/contests/dp/tasks/dp_y) Medium
- [Bracket Sequences II](https://cses.fi/problemset/task/2187) Hard
- [Permutation](https://atcoder.jp/contests/dp/tasks/dp_t) Hard
- [Counting Tilings](https://cses.fi/problemset/task/2181) Hard
