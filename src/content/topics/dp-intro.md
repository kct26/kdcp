---
title: Introduction to DP
summary: Solve each small subproblem once, store it, and build bigger answers from it.
---

**Dynamic programming** (DP) solves a problem by solving smaller versions of it first and storing their answers in a table, so that no subproblem is solved twice. Use it when the same subproblems appear again and again, as in counting ways, minimum cost, or best value problems.

## How it works

The plain recursive Fibonacci $f(n) = f(n - 1) + f(n - 2)$ calls $f(3)$ many times; the number of calls grows like $1.6^n$. Storing each $f(i)$ the first time it is computed makes the work $O(n)$.

```tree
("f(5)" ("f(4)" ("f(3)" ("f(2)") ("f(1)")) ("f(2)")) ("f(3)" ("f(2)") ("f(1)")))
hl2 "f(3)"
cap Without storing answers, `f(3)` is computed twice and `f(2)` three times. A DP table computes each value once.
```

Every DP is described by four things. Write them down before coding.

## Steps

### State
One sentence saying what `dp[i]` (or `dp[i][j]`) means. For example: `dp[s]` is the number of ways to get the sum `s`.

### Transition
How a state is built from smaller ones. For example: the last die shows $1$ to $6$, so `dp[s] = dp[s-1] + ... + dp[s-6]`.

### Base case
The smallest states, set by hand. For example: `dp[0] = 1` (one way to make the sum $0$: throw nothing).

### Order and answer
Fill the table so that every state is computed after the states it uses, then read the answer. **Complexity:** the number of states times the work per transition.

```cpp
// Dice Combinations: ways to get sum n with dice throws (order matters)
const int MOD = 1000000007;
int n = 4;
vector<long long> dp(n + 1, 0);
dp[0] = 1;
for (int s = 1; s <= n; s++)
    for (int d = 1; d <= 6 && d <= s; d++)
        dp[s] = (dp[s] + dp[s - d]) % MOD;
cout << dp[n] << '\n';   // 8
```

```array
index 0
dp: 1 1 2 4 8
hl 4
cap For $n = 4$: $dp[4] = dp[3] + dp[2] + dp[1] + dp[0] = 4 + 2 + 1 + 1 = 8$.
```

## Example: Frog 1
**Problem.** A frog starts on stone $1$ and wants to reach stone $n$. From stone $i$ it can jump to $i + 1$ or $i + 2$, paying $|h_i - h_j|$ for a jump to $j$. Find the smallest total cost.

**Idea.** State: `dp[i]` is the cheapest cost to reach stone $i$. The last jump came from $i - 1$ or $i - 2$, so
$dp[i] = \min(dp[i - 1] + |h_i - h_{i-1}|,\ dp[i - 2] + |h_i - h_{i-2}|)$. Base case $dp[1] = 0$; fill from left to right; the answer is $dp[n]$. $O(n)$.

```array
index 1
h: 10 30 40 20
dp: 0 20 30 30
hl 1:3
cap $dp[4] = \min(dp[3] + |20 - 40|,\ dp[2] + |20 - 30|) = \min(50, 30) = 30$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];
    vector<long long> dp(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + abs(h[i] - h[i - 1]);
        if (i >= 3) dp[i] = min(dp[i], dp[i - 2] + abs(h[i] - h[i - 2]));
    }
    cout << dp[n] << '\n';
}
```

## Example: Book Shop
**Problem.** There are $n$ books; book $i$ costs $h_i$ and has $s_i$ pages. With at most $x$ money, buy each book at most once to get as many pages as possible. This is the **0/1 knapsack**.

**Idea.** State: `dp[c]` is the most pages with total price at most $c$, using the books seen so far. For a new book, either skip it or buy it: $dp[c] = \max(dp[c],\ dp[c - h_i] + s_i)$. Loop $c$ **downwards**, so `dp[c - h_i]` still describes the books before this one and each book is used at most once. $O(n \cdot x)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> h(n), s(n);
    for (auto& v : h) cin >> v;
    for (auto& v : s) cin >> v;
    vector<int> dp(x + 1, 0);
    for (int i = 0; i < n; i++)
        for (int c = x; c >= h[i]; c--)   // downwards: each book once
            dp[c] = max(dp[c], dp[c - h[i]] + s[i]);
    cout << dp[x] << '\n';
}
```

## Example: Edit Distance
**Problem.** Find the least number of insertions, deletions and replacements of single characters that turn string $a$ into string $b$.

**Idea.** State: `dp[i][j]` is the edit distance between the first $i$ characters of $a$ and the first $j$ of $b$. Look at the last characters: delete $a_i$ ($dp[i-1][j] + 1$), insert $b_j$ ($dp[i][j-1] + 1$), or match them ($dp[i-1][j-1]$, plus $1$ if they differ). Base cases: $dp[i][0] = i$, $dp[0][j] = j$. $O(|a| \cdot |b|)$.

```array
. L O V E
0 1 2 3 4
M: 1 1 2 3 4
O: 2 2 1 2 3
V: 3 3 2 1 2
I: 4 4 3 2 2
E: 5 5 4 3 2
hl 6:4
cap The table for MOVIE → LOVE (rows: prefixes of MOVIE). The answer $2$ is in the corner: replace M with L, delete I.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                            dp[i - 1][j - 1] + (a[i - 1] != b[j - 1])});
    cout << dp[n][m] << '\n';
}
```

## Common mistakes
- Not writing down what the state means: then the transition is easy to get wrong.
- Filling the table in an order where a state uses one that is not computed yet.
- In 0/1 knapsack, looping capacity upwards: then one item can be used many times.
- Forgetting the modulo, or the base case `dp[0] = 1` in counting problems.

## Problems
- [Frog 1](https://atcoder.jp/contests/dp/tasks/dp_a) Easy
- [Dice Combinations](https://cses.fi/problemset/task/1633) Easy
- [Minimizing Coins](https://cses.fi/problemset/task/1634) Easy
- [Book Shop](https://cses.fi/problemset/task/1158) Easy
- [LCS](https://atcoder.jp/contests/dp/tasks/dp_f) Medium
- [Edit Distance](https://cses.fi/problemset/task/1639) Medium
- [Knapsack](https://open.kattis.com/problems/knapsack) Medium
