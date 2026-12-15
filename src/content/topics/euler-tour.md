---
title: Euler Tour on Trees
summary: Flatten a tree into an array so that every subtree is one contiguous range.
---

Number the nodes in the order a DFS first visits them. A DFS finishes the whole subtree of $v$ before leaving $v$, so the subtree of $v$ gets **consecutive** numbers. With $\mathit{tin}[v]$ the number of $v$ and $\mathit{tout}[v]$ the largest number in its subtree, "the subtree of $v$" becomes the range $[\mathit{tin}[v], \mathit{tout}[v]]$, and every array structure (prefix sums, Fenwick tree, segment tree) works on trees.

## How it works

```tree
(1 (2 (4) (5)) (3))
hl 2 4 5
```

```array
index 0
node: 1 2 4 5 3
range 1 3 subtree of 2
cap Nodes in DFS order: $\mathit{tin}[2] = 1$ and $\mathit{tout}[2] = 3$, so the subtree $\{2, 4, 5\}$ is positions $1$ to $3$.
```

## Steps

### `tin[v]` and `tout[v]`
Visit the nodes in DFS order and give each the next number. Then $\mathit{tout}[v] = \mathit{tin}[v] + \mathrm{size}[v] - 1$. An explicit stack avoids deep recursion. **Complexity:** $O(n)$.

```cpp
int n = 5;
vector<vector<int>> adj = {{}, {2, 3}, {1, 4, 5}, {1}, {2}, {2}};
vector<int> tin(n + 1), tout(n + 1), parent(n + 1, 0), order, st = {1};
while (!st.empty()) {
    int v = st.back();
    st.pop_back();
    tin[v] = order.size();
    order.push_back(v);
    for (int i = (int)adj[v].size() - 1; i >= 0; i--)   // reversed, so children come out in order
        if (adj[v][i] != parent[v]) parent[adj[v][i]] = v, st.push_back(adj[v][i]);
}
vector<int> size(n + 1, 1);
for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
for (int v = 1; v <= n; v++) tout[v] = tin[v] + size[v] - 1;
for (int v : order) cout << v << ' ';
cout << tin[2] << ' ' << tout[2] << '\n';   // 1 2 4 5 3 1 3
```

### Subtree queries
Put the value of $v$ at position $\mathit{tin}[v]$. A subtree sum is a range sum over $[\mathit{tin}[v], \mathit{tout}[v]]$; changing one value is a point update. With a Fenwick tree: **Complexity:** $O(\log n)$ each.

### Root-to-node path queries
Turn it around: a value at $v$ counts for every node in the subtree of $v$. Changing it is a range add on $[\mathit{tin}[v], \mathit{tout}[v]]$, and the path sum from the root to $u$ is the point value at $\mathit{tin}[u]$. **Complexity:** $O(\log n)$ each.

## Example: Subtree Queries
**Problem.** A tree with $n \le 2 \cdot 10^5$ nodes rooted at $1$, each with a value. Queries: `1 s x` sets the value of node $s$ to $x$; `2 s` prints the sum of values in the subtree of $s$.

**Idea.** Euler tour, then a Fenwick tree over positions. Setting a value adds the difference to its position; a subtree sum is a range sum. $O((n + q) \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> val(n + 1);
    for (int v = 1; v <= n; v++) scanf("%lld", &val[v]);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> tin(n + 1), parent(n + 1, 0), order, st = {1};
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        tin[v] = order.size() + 1;   // 1-based for the Fenwick tree
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) parent[w] = v, st.push_back(w);
    }
    vector<int> size(n + 1, 1);
    for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
    vector<long long> bit(n + 1, 0);
    auto add = [&](int i, long long d) { for (; i <= n; i += i & -i) bit[i] += d; };
    auto sum = [&](int i) { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
    for (int v = 1; v <= n; v++) add(tin[v], val[v]);
    while (q--) {
        int type, s;
        scanf("%d %d", &type, &s);
        if (type == 1) {
            long long x;
            scanf("%lld", &x);
            add(tin[s], x - val[s]);
            val[s] = x;
        } else {
            printf("%lld\n", sum(tin[s] + size[s] - 1) - sum(tin[s] - 1));
        }
    }
}
```

## Example: Path Queries
**Problem.** The same tree and updates, but `2 s` asks for the sum of values on the path from the root to $s$.

**Idea.** The value of $v$ is on the path to $u$ exactly when $u$ is in the subtree of $v$. So add the value of $v$ to the whole range $[\mathit{tin}[v], \mathit{tout}[v]]$ (a Fenwick tree over differences: $+x$ at the start, $-x$ after the end), and a query is the prefix sum at $\mathit{tin}[s]$. $O((n + q) \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<long long> val(n + 1);
    for (int v = 1; v <= n; v++) scanf("%lld", &val[v]);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> tin(n + 1), parent(n + 1, 0), order, st = {1};
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        tin[v] = order.size() + 1;
        order.push_back(v);
        for (int w : adj[v])
            if (w != parent[v]) parent[w] = v, st.push_back(w);
    }
    vector<int> size(n + 1, 1);
    for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
    vector<long long> bit(n + 2, 0);
    auto add = [&](int i, long long d) { for (; i <= n; i += i & -i) bit[i] += d; };
    auto sum = [&](int i) { long long s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
    auto addSubtree = [&](int v, long long d) { add(tin[v], d); add(tin[v] + size[v], -d); };
    for (int v = 1; v <= n; v++) addSubtree(v, val[v]);
    while (q--) {
        int type, s;
        scanf("%d %d", &type, &s);
        if (type == 1) {
            long long x;
            scanf("%lld", &x);
            addSubtree(s, x - val[s]);
            val[s] = x;
        } else {
            printf("%lld\n", sum(tin[s]));
        }
    }
}
```

## Common mistakes
- Using node numbers instead of $\mathit{tin}$ numbers as array positions.
- An off-by-one in $\mathit{tout}$: the subtree of $v$ has $\mathrm{size}[v]$ positions, ending at $\mathit{tin}[v] + \mathrm{size}[v] - 1$.
- Recursive DFS that overflows the stack on a long path.
- Setting a value with `add(x)` instead of adding the difference `x - val[s]`.

## Problems
- [Subtree Queries](https://cses.fi/problemset/task/1137) Easy
- [Path Queries](https://cses.fi/problemset/task/1138) Medium
- [New Year Tree](https://codeforces.com/problemset/problem/620/E) Medium
- [Water Tree](https://codeforces.com/problemset/problem/343/D) Hard
