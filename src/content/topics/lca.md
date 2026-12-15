---
title: Lowest Common Ancestor
summary: Binary lifting for the LCA, the k-th ancestor and distances in a tree.
---

The **lowest common ancestor** (LCA) of nodes $a$ and $b$ in a rooted tree is the deepest node that is an ancestor of both. Every path in a tree goes up from $a$ to $\mathrm{lca}(a, b)$ and down to $b$, so the LCA answers distance and path questions. **Binary lifting** finds it in $O(\log n)$ after $O(n \log n)$ preparation.

## How it works

Store `up[k][v]`, the ancestor of $v$ that is $2^k$ steps up. Any jump of $d$ steps is a sum of powers of two, so it takes at most $\log n$ table lookups. To find the LCA, first lift the deeper node to the same depth, then lift both nodes together by the largest jumps that keep them **different**; they end just below the LCA.

```tree
(1 (2 (4) (5 (6))) (3))
hl 2 2-4 2-5 5-6
cap $\mathrm{lca}(4, 6) = 2$. The path from $4$ to $6$ goes up to $2$ and down again: $\mathrm{dist}(4, 6) = 2 + 3 - 2 \cdot 1 = 3$ (depths $2$, $3$ and $1$).
```

## Operations

### `up[k][v]`
`up[0][v]` is the parent (the root is its own parent, so jumps past the root stay there), and `up[k][v] = up[k-1][up[k-1][v]]`: two jumps of $2^{k-1}$. **Complexity:** $O(n \log n)$ time and memory.

### `kthAncestor(v, k)`
For every bit $i$ set in $k$, jump with `up[i]`. **Complexity:** $O(\log n)$.

### `lca(a, b)`
Lift the deeper node by the depth difference. If the nodes are now equal, that is the answer. Otherwise, for $k$ from large to small, jump both when `up[k][a] != up[k][b]`; the answer is then `up[0][a]`. **Complexity:** $O(\log n)$.

### `dist(a, b)`
$\mathrm{depth}[a] + \mathrm{depth}[b] - 2 \cdot \mathrm{depth}[\mathrm{lca}(a, b)]$. **Complexity:** $O(\log n)$.

```cpp
// the tree above: parent of each node (the root 1 is its own parent)
int n = 6, LOG = 3;
vector<int> depth = {0, 0, 1, 1, 2, 2, 3};
vector<vector<int>> up(LOG, vector<int>(n + 1));
up[0] = {0, 1, 1, 1, 2, 2, 5};
for (int k = 1; k < LOG; k++)
    for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
auto lca = [&](int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    for (int k = LOG - 1; k >= 0; k--)
        if (depth[a] - (1 << k) >= depth[b]) a = up[k][a];   // same depth
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; k--)
        if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
    return up[0][a];
};
auto dist = [&](int a, int b) { return depth[a] + depth[b] - 2 * depth[lca(a, b)]; };
cout << lca(4, 6) << ' ' << lca(6, 3) << ' ' << dist(4, 6) << '\n';   // 2 1 3
```

## Example: Company Queries II
**Problem.** A company of $n \le 2 \cdot 10^5$ employees; employee $1$ is the boss of everyone, and every other employee has one direct boss. Answer $q$ queries: the lowest common boss of employees $a$ and $b$.

**Idea.** The bosses form a tree rooted at $1$; the answer is exactly $\mathrm{lca}(a, b)$. Depths come from a BFS from the root. $O((n + q) \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    const int LOG = 18;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 1)), children(n + 1);
    for (int v = 2; v <= n; v++) {
        scanf("%d", &up[0][v]);
        children[up[0][v]].push_back(v);
    }
    vector<int> depth(n + 1, 0), order = {1};
    for (int i = 0; i < (int)order.size(); i++)
        for (int c : children[order[i]]) depth[c] = depth[order[i]] + 1, order.push_back(c);
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    while (q--) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (depth[a] < depth[b]) swap(a, b);
        for (int k = LOG - 1; k >= 0; k--)
            if (depth[a] - (1 << k) >= depth[b]) a = up[k][a];
        if (a != b) {
            for (int k = LOG - 1; k >= 0; k--)
                if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
            a = up[0][a];
        }
        printf("%d\n", a);
    }
}
```

## Example: Counting Paths
**Problem.** A tree with $n$ nodes and $m$ paths, each given by its two ends. For every node, count the paths that go through it.

**Idea.** Use a difference array on the tree, like prefix sums but from the leaves up. For a path $a$–$b$ with $l = \mathrm{lca}(a, b)$, add $1$ at $a$ and at $b$, subtract $1$ at $l$ and at the parent of $l$. Then the count of a node is the sum of these marks over its subtree: the path is counted exactly on the nodes between $a$, $b$ and $l$. $O((n + m) \log n)$.

```array
index 1
node: 1 2 3 4 5
mark: -1 0 0 1 0
sum: 0 0 1 1 0
hl 2:2 2:3
cap Path $3$–$4$ in the tree $1\text{-}2$, $1\text{-}3$, $3\text{-}4$, $3\text{-}5$: $+1$ at $3$ and $4$, $-1$ at the LCA $3$ and at its parent $1$ (net marks shown). Subtree sums give $1$ exactly on $3$ and $4$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    const int LOG = 18;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 1));
    vector<int> depth(n + 1, 0), order = {1};
    up[0][1] = 0;   // marks "no parent" while building the order
    for (int i = 0; i < (int)order.size(); i++)
        for (int w : adj[order[i]])
            if (w != up[0][order[i]]) up[0][w] = order[i], depth[w] = depth[order[i]] + 1, order.push_back(w);
    up[0][1] = 1;
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        for (int k = LOG - 1; k >= 0; k--)
            if (depth[a] - (1 << k) >= depth[b]) a = up[k][a];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    };
    vector<long long> mark(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        int l = lca(a, b);
        mark[a]++, mark[b]++, mark[l]--;
        if (l != 1) mark[up[0][l]]--;
    }
    for (int i = n - 1; i > 0; i--) mark[up[0][order[i]]] += mark[order[i]];   // subtree sums
    for (int v = 1; v <= n; v++) printf("%lld ", mark[v]);
    printf("\n");
}
```

## Common mistakes
- Forgetting to bring both nodes to the same depth before lifting them together.
- Lifting while `up[k][a] == up[k][b]`: that can jump past the LCA; lift only while they differ.
- A table with too few levels: $2^{\mathrm{LOG}}$ must exceed the depth, so use $18$ for $n = 2 \cdot 10^5$.
- Recursive DFS on a path-shaped tree with $2 \cdot 10^5$ nodes; a BFS order avoids deep recursion.

## Problems
- [Company Queries I](https://cses.fi/problemset/task/1687) Easy
- [Company Queries II](https://cses.fi/problemset/task/1688) Easy
- [Distance Queries](https://cses.fi/problemset/task/1135) Easy
- [Counting Paths](https://cses.fi/problemset/task/1136) Medium
- [Fools and Roads](https://codeforces.com/problemset/problem/191/C) Medium
