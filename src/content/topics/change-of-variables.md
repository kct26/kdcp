---
title: Change of Variables
summary: Swap what is the state and what is the value, or rewrite the formula in new coordinates.
---

Sometimes the obvious way to set up a problem is far too big, but describing the same thing with different variables makes it small. Two common tricks: swap which quantity is the DP index and which is the stored value, and change coordinates so that a hard formula becomes an easy one.

## How it works

Look at the limits. If one quantity is huge (like a weight up to $10^9$) and another is small (like a total value up to $10^5$), make the **small** one the index of the DP, and store the other as the value. For formulas with absolute values, a substitution can remove the absolute values entirely.

```array
point: A B C
x: 1 2 3
y: 1 4 2
u: 2 6 5
v: 0 -2 1
hl 3:0 3:1
cap After the change $u = x + y$, $v = x - y$, the farthest pair is read off from the extremes: $u$ goes from $2$ to $6$, so the answer is at least $4$.
```

## Steps

### Swap the state and the value
Knapsack usually stores `dp[weight] = best value`. With weights up to $10^9$ that table is too big, so store `dp[value] = smallest weight` instead and take the largest value whose weight fits. **Complexity:** $O(n \cdot V)$ for total value $V$.

```cpp
// items (weight, value); capacity 8; values are small
vector<pair<long long, int>> items = {{3, 30}, {4, 50}, {5, 60}};
long long W = 8;
int V = 140;
const long long INF = 1e18;
vector<long long> dp(V + 1, INF);   // dp[v] = smallest weight with value exactly v
dp[0] = 0;
for (auto [w, v] : items)
    for (int s = V; s >= v; s--) dp[s] = min(dp[s], dp[s - v] + w);
int best = 0;
for (int s = 0; s <= V; s++)
    if (dp[s] <= W) best = s;
cout << best << '\n';   // 90: weights 3 + 5
```

### Rotate Manhattan distance
With $u = x + y$ and $v = x - y$:

$$
|x_1 - x_2| + |y_1 - y_2| = \max\big(|u_1 - u_2|,\ |v_1 - v_2|\big)
$$

So the largest Manhattan distance between any two points is $\max(u_{\max} - u_{\min},\ v_{\max} - v_{\min})$. **Complexity:** $O(n)$.

```cpp
vector<pair<long long, long long>> pts = {{1, 1}, {2, 4}, {3, 2}};
long long mxU = LLONG_MIN, mnU = LLONG_MAX, mxV = LLONG_MIN, mnV = LLONG_MAX;
for (auto [x, y] : pts) {
    mxU = max(mxU, x + y); mnU = min(mnU, x + y);
    mxV = max(mxV, x - y); mnV = min(mnV, x - y);
}
cout << max(mxU - mnU, mxV - mnV) << '\n';   // 4: from (1, 1) to (2, 4)
```

### Fix the variable with the small range
If one variable has only a few possible values, loop over all of them; for each, the rest of the problem often becomes greedy or one-dimensional. **Complexity:** (number of values) times the cost of the rest.

## Example: Knapsack 2
**Problem.** $n \le 100$ items with weights $w_i \le 10^9$ and values $v_i \le 1000$; the bag holds total weight $W \le 10^9$. Maximize the total value.

**Idea.** A `dp[weight]` table would have $10^9$ entries. But the total value is at most $100 \cdot 1000 = 10^5$, so use `dp[v]` = the smallest weight that reaches value exactly $v$ (0/1 knapsack, loop $v$ downwards). The answer is the largest $v$ with `dp[v]` $\le W$. $O(n \cdot 10^5)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long W;
    cin >> n >> W;
    vector<long long> w(n);
    vector<int> v(n);
    for (int i = 0; i < n; i++) cin >> w[i] >> v[i];
    int V = accumulate(v.begin(), v.end(), 0);
    vector<long long> dp(V + 1, LLONG_MAX / 2);
    dp[0] = 0;
    for (int i = 0; i < n; i++)
        for (int s = V; s >= v[i]; s--) dp[s] = min(dp[s], dp[s - v[i]] + w[i]);
    int best = 0;
    for (int s = 0; s <= V; s++)
        if (dp[s] <= W) best = s;
    cout << best << '\n';
}
```

## Example: Dist Max
**Problem.** Given $n \le 2 \cdot 10^5$ points, find the largest Manhattan distance $|x_i - x_j| + |y_i - y_j|$ between two of them.

**Idea.** Checking all pairs is $O(n^2)$. After the change of variables $u = x + y$, $v = x - y$ the distance is $\max(|u_i - u_j|, |v_i - v_j|)$, and the largest $|u_i - u_j|$ over all pairs is just $u_{\max} - u_{\min}$. So the answer needs only four numbers. $O(n)$.

```graph
node A@0,2 B@1,0 C@2,1
edge A-B:4 A-C:3 B-C:3
hl A B A-B
cap Points $A(1, 1)$, $B(2, 4)$, $C(3, 2)$ with their Manhattan distances. $u = x + y$ is $2, 6, 5$ and $v = x - y$ is $0, -2, 1$, so the answer is $\max(6 - 2,\ 1 - (-2)) = 4$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long mxU = LLONG_MIN, mnU = LLONG_MAX, mxV = LLONG_MIN, mnV = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        mxU = max(mxU, x + y); mnU = min(mnU, x + y);
        mxV = max(mxV, x - y); mnV = min(mnV, x - y);
    }
    cout << max(mxU - mnU, mxV - mnV) << '\n';
}
```

## Common mistakes
- Making the big quantity the DP index out of habit; always compare the limits first.
- With `dp[value] = min weight`, starting unreachable values at $0$ instead of a large number.
- Forgetting that the rotation also turns "within distance $d$" (a diamond) into "within $d$ in both $u$ and $v$" (a square).
- Summing `INF + w` and overflowing; use `LLONG_MAX / 2` as infinity.

## Problems
- [Knapsack 2](https://atcoder.jp/contests/dp/tasks/dp_e) Easy
- [Dist Max](https://atcoder.jp/contests/abc178/tasks/abc178_e) Easy
- [Two Sets II](https://cses.fi/problemset/task/1093) Medium
- [Money Sums](https://cses.fi/problemset/task/1745) Easy
- [Elevator Rides](https://cses.fi/problemset/task/1653) Hard
