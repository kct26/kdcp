---
title: DP: Intervals & Games
summary: DP over segments from l to r, filled from short segments to long ones.
---

When the answer for a segment $[l, r]$ of an array depends on smaller segments inside it, use `dp[l][r]`. This covers two-player games where players take from the ends, and problems where a segment is split into two parts or merged step by step.

## How it works

A segment $[l, r]$ only uses shorter segments, so fill the table by **length**: first all segments of length $1$, then length $2$, and so on. Equivalently, loop $l$ from right to left and $r$ from $l$ to the right. There are $O(n^2)$ segments.

```array
1 2 3 4
1: ✓ ✓ ✓ ✓
2: . ✓ ✓ ✓
3: . . ✓ ✓
4: . . . ✓
hl 1:3
cap `dp[l][r]` for $n = 4$: only $l \le r$ is used. The answer `dp[1][4]` (green) is filled last, after all shorter segments.
```

## Steps

### Take from the ends
In a game where players take the first or last element, let `dp[l][r]` = (my score) − (opponent's score) when it is my turn and $a_l, \ldots, a_r$ are left. I take $a_l$ or $a_r$, and then the opponent faces the rest:
$dp[l][r] = \max(a_l - dp[l+1][r],\ a_r - dp[l][r-1])$. **Complexity:** $O(n^2)$.

### Split point
If a segment is built from two smaller segments joined at some $k$, try every $k$:

$$
dp[l][r] = \min_{l \le k < r} \big(dp[l][k] + dp[k+1][r]\big) + \mathrm{cost}(l, r)
$$

**Complexity:** $O(n^3)$, fine for $n \le 400$.

```cpp
// cheapest way to merge 4 slimes; merging costs the total size
vector<long long> a = {10, 20, 30, 40};
int n = a.size();
vector<long long> pre(n + 1, 0);
for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
vector<vector<long long>> dp(n, vector<long long>(n, 0));
for (int len = 2; len <= n; len++)
    for (int l = 0; l + len - 1 < n; l++) {
        int r = l + len - 1;
        dp[l][r] = LLONG_MAX;
        for (int k = l; k < r; k++) dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r]);
        dp[l][r] += pre[r + 1] - pre[l];
    }
cout << dp[0][n - 1] << '\n';   // 190
```

## Example: Removal Game
**Problem.** A row of $n$ numbers. Two players alternately take the first or the last number; both play optimally. What is the first player's score?

**Idea.** Use `dp[l][r]` = score difference for the player to move, as above. The two scores add up to the total sum $S$ and differ by $D = dp[1][n]$, so the first player gets $\dfrac{S + D}{2}$. Fill $l$ from right to left. $O(n^2)$.

```array
a: 4 5 1 3
hl 1 3
hl2 0 2
cap The first player should take $3$, not the bigger end $4$. Whatever the second player takes next ($4$ or $1$), the first player then gets $5$: a score of $3 + 5 = 8$ (green). Taking $4$ first would only give $7$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long total = accumulate(a.begin(), a.end(), 0LL);
    vector<vector<long long>> d(n, vector<long long>(n));
    for (int l = n - 1; l >= 0; l--)
        for (int r = l; r < n; r++)
            d[l][r] = (l == r) ? a[l] : max(a[l] - d[l + 1][r], a[r] - d[l][r - 1]);
    cout << (total + d[0][n - 1]) / 2 << '\n';
}
```

## Example: Slimes
**Problem.** $n$ slimes stand in a row with sizes $a_i$. Merging two neighbouring slimes costs the sum of their sizes and creates one slime of that size. Merge everything into one slime with the smallest total cost.

**Idea.** The last merge joins the slime made from $[l, k]$ with the one made from $[k+1, r]$, and costs the total size of $[l, r]$ no matter how the parts were built. So `dp[l][r]` = $\min_k (dp[l][k] + dp[k+1][r])$ + the sum of $a_l, \ldots, a_r$, with prefix sums for the range sum. $O(n^3)$ for $n \le 400$.

```tree
(100 (60 (30 (10) (20)) (30)) (40))
cap The best order for $10, 20, 30, 40$: merge $10 + 20$, then add $30$, then $40$. Cost $30 + 60 + 100 = 190$. Merging $10 + 20$ and $30 + 40$ first would cost $200$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n), pre(n + 1, 0);
    for (int i = 0; i < n; i++) cin >> a[i], pre[i + 1] = pre[i] + a[i];
    vector<vector<long long>> dp(n, vector<long long>(n, 0));
    for (int len = 2; len <= n; len++)
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            dp[l][r] = LLONG_MAX;
            for (int k = l; k < r; k++) dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r]);
            dp[l][r] += pre[r + 1] - pre[l];
        }
    cout << dp[0][n - 1] << '\n';
}
```

## Common mistakes
- Filling `dp[l][r]` before the shorter segments it needs: loop by length, or $l$ downwards.
- In games, mixing up "my score" with "score difference"; the difference makes the recurrence one line.
- Forgetting the cost term in split-point DPs, or adding it inside the loop over $k$.
- $O(n^3)$ with $n = 5000$: interval DP with a split point is only for small $n$.

## Problems
- [Removal Game](https://cses.fi/problemset/task/1097) Easy
- [Deque](https://atcoder.jp/contests/dp/tasks/dp_l) Easy
- [Slimes](https://atcoder.jp/contests/dp/tasks/dp_n) Medium
- [Rectangle Cutting](https://cses.fi/problemset/task/1744) Medium
- [Clear the String](https://codeforces.com/problemset/problem/1132/F) Hard
- [Zuma](https://codeforces.com/problemset/problem/607/B) Hard
