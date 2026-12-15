---
title: Expected Value
summary: The average result of a random process, found with linearity of expectation or a DP.
---

The **expected value** $E[X]$ of a random quantity $X$ is its average over many repetitions: each possible value times its probability, added up. A die shows $3.5$ on average. Two tools solve most problems: linearity of expectation, which splits a hard quantity into easy pieces, and a DP over states.

## How it works

**Linearity of expectation**: $E[X + Y] = E[X] + E[Y]$, always, even when $X$ and $Y$ depend on each other. So write the quantity as a sum of **indicator variables** (each is $1$ if some event happens, else $0$); the expected value of an indicator is just the probability of its event.

For example, in a random permutation of $n$ elements, element $i$ stays in place with probability $\dfrac{1}{n}$. There are $n$ elements, so the expected number of fixed points is $n \cdot \dfrac{1}{n} = 1$, without ever looking at how the events depend on each other.

```array
perm: 123 132 213 231 312 321
fixed: 3 1 1 0 0 1
hl 1:0 1:1 1:2 1:5
cap The $6$ permutations of $1, 2, 3$ have $3 + 1 + 1 + 0 + 0 + 1 = 6$ fixed points in total: on average exactly $1$.
```

## Steps

### Definition
$E[X] = \sum x \cdot P(X = x)$ over all values $x$. **Complexity:** the number of values.

```cpp
double e = 0;
for (int face = 1; face <= 6; face++) e += face * (1.0 / 6);
cout << e << '\n';   // 3.5
```

### Linearity and indicators
Split the quantity into indicators, find the probability of each event, and add them. The pieces may depend on each other; linearity does not care.

### Expectation DP
`E[state]` = the expected remaining cost from that state. From the end state $E = 0$; otherwise

$$
E[s] = \sum_{t} P(s \to t) \cdot \big(\mathrm{cost}(s \to t) + E[t]\big).
$$

### A state that can stay the same
If a move can lead back to the same state, $E[s]$ appears on both sides; solve for it. Example: throw a die until it shows $6$. $E = 1 + \dfrac{5}{6} E$, so $E = 6$.

```cpp
// check E = 1 + 5/6 E by repeating the formula until it settles
double E = 0;
for (int it = 0; it < 1000; it++) E = 1 + 5.0 / 6 * E;
cout << E << '\n';   // 6
```

## Example: Sushi
**Problem.** $n \le 300$ plates hold $1$, $2$ or $3$ sushi pieces. Each step, pick a plate uniformly at random; if it has sushi, eat one piece. What is the expected number of steps to eat everything?

**Idea.** Only the counts matter: $a$, $b$, $c$ = plates with $1$, $2$, $3$ pieces. A step picks an empty plate with probability $\dfrac{n - s}{n}$ where $s = a + b + c$, which stays in the same state. Solving $E = 1 + \dfrac{n - s}{n} E + \ldots$ for $E$ gives

$$
E(a, b, c) = \frac{n + a\,E(a-1, b, c) + b\,E(a+1, b-1, c) + c\,E(a, b+1, c-1)}{s}.
$$

Fill the table with $c$ outermost, then $b$, then $a$, so every state on the right is ready. $O(n^3)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int cnt[4] = {0, 0, 0, 0};
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cnt[x]++;
    }
    int N = n + 1;
    vector<double> E(N * N * N, 0.0);
    auto at = [&](int a, int b, int c) -> double& { return E[(a * N + b) * N + c]; };
    for (int c = 0; c <= n; c++)
        for (int b = 0; b + c <= n; b++)
            for (int a = 0; a + b + c <= n; a++) {
                int s = a + b + c;
                if (s == 0) continue;
                double r = n;
                if (a > 0) r += a * at(a - 1, b, c);
                if (b > 0) r += b * at(a + 1, b - 1, c);
                if (c > 0) r += c * at(a, b + 1, c - 1);
                at(a, b, c) = r / s;
            }
    cout << fixed << setprecision(10) << at(cnt[1], cnt[2], cnt[3]) << '\n';
}
```

## Example: Game on Tree
**Problem.** A rooted tree has $n$ nodes, root $1$. Each step, pick a remaining node uniformly at random and delete its whole subtree. Find the expected number of steps until the tree is empty.

**Idea.** The number of steps is the number of nodes that are picked **directly**. Node $v$ is picked directly exactly when it comes before all of its ancestors in the random order, and among these $\mathrm{depth}(v)$ nodes (counting $v$, root at depth $1$) each is equally likely to come first. So by linearity the answer is $\sum_v \dfrac{1}{\mathrm{depth}(v)}$.

```tree
(1 (2 (4)) (3))
cap Depths $1, 2, 2, 3$: the expected number of steps is $1 + \frac{1}{2} + \frac{1}{2} + \frac{1}{3} \approx 2.33$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> depth(n + 1, 0);
    queue<int> q;   // BFS from the root to get the depths
    depth[1] = 1;
    q.push(1);
    double answer = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        answer += 1.0 / depth[u];
        for (int v : adj[u])
            if (depth[v] == 0) {
                depth[v] = depth[u] + 1;
                q.push(v);
            }
    }
    cout << fixed << setprecision(10) << answer << '\n';
}
```

## Common mistakes
- Multiplying expectations: $E[XY] = E[X] \cdot E[Y]$ only for independent variables; adding them is always fine.
- Forgetting the "stay in the same state" move, which makes the recurrence loop forever.
- Filling the DP in an order where a needed state is not ready.
- Counting depth from $0$ in Game on Tree: the root must have depth $1$.

## Problems
- [Little Pony and Expected Maximum](https://codeforces.com/problemset/problem/453/A) Easy
- [Candy Lottery](https://cses.fi/problemset/task/1727) Easy
- [Moving Robots](https://cses.fi/problemset/task/1726) Medium
- [Sushi](https://atcoder.jp/contests/dp/tasks/dp_j) Medium
- [Game on Tree](https://codeforces.com/problemset/problem/280/C) Medium
