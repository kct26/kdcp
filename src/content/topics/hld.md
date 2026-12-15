---
title: Heavy-Light Decomposition
summary: Split a tree into chains so that every path crosses only O(log n) of them, for path queries with updates.
---

**Heavy-light decomposition** (HLD) cuts a tree into vertical chains and lays each chain out as a contiguous block of an array. Any path between two nodes then consists of $O(\log n)$ pieces of chains, so a segment tree over the array answers path queries (sum, maximum, …) with updates in $O(\log^2 n)$.

## How it works

For each node, its child with the largest subtree is its **heavy** child; the edge to it is heavy, the others are light. Heavy edges join into chains. Going down a light edge from $v$ to $c$ means $\mathrm{size}[c] \le \mathrm{size}[v] / 2$, so the subtree size at least halves: a path from any node to the root uses at most $\log_2 n$ light edges, and so touches at most $\log_2 n + 1$ chains.

```tree
(1 (2 (4 (7)) (5)) (3 (6)))
hl 1-2 2-4 4-7 3-6
cap Heavy edges in green. The chains are $1, 2, 4, 7$, then $3, 6$, then $5$. A path such as $7 \to 6$ uses parts of two chains, plus the light edge $1$–$3$.
```

## Steps

### Sizes and heavy children
Compute subtree sizes from the leaves up, and for each node remember the child with the largest size. **Complexity:** $O(n)$.

### Chains and positions
Walk down every chain from its top node (its **head**), giving the nodes consecutive positions and recording `head[v]`. A node starts a new chain when it is the root or not the heavy child of its parent. **Complexity:** $O(n)$.

### Path query
While $a$ and $b$ are on different chains, take the one whose head is deeper, query the range from its head to it, and jump to the parent of that head. When both are on one chain, query the range between them. **Complexity:** $O(\log n)$ chain pieces, $O(\log^2 n)$ with a segment tree.

### Point update
The value of $v$ is at position `pos[v]`: a normal segment tree update. **Complexity:** $O(\log n)$.

## Example: Path Queries II
**Problem.** A tree with $n \le 2 \cdot 10^5$ nodes, each with a value. Queries: `1 s x` sets the value of $s$ to $x$; `2 a b` prints the largest value on the path from $a$ to $b$.

**Idea.** HLD with a bottom-up maximum segment tree over the positions. The nodes are taken in BFS order, so sizes and heavy children come from one backwards pass, and the chains from one forward pass. $O((n + q) \log^2 n)$; fast input and output matter here.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> val(n + 1);
    for (int v = 1; v <= n; v++) scanf("%d", &val[v]);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> order = {1}, parent(n + 1, 0), depth(n + 1, 0);
    for (int i = 0; i < n; i++)
        for (int w : adj[order[i]])
            if (w != parent[order[i]]) parent[w] = order[i], depth[w] = depth[order[i]] + 1, order.push_back(w);
    vector<int> size(n + 1, 1), heavy(n + 1, 0);
    for (int i = n - 1; i > 0; i--) {   // children before parents
        int v = order[i], p = parent[v];
        size[p] += size[v];
        if (heavy[p] == 0 || size[v] > size[heavy[p]]) heavy[p] = v;
    }
    vector<int> head(n + 1), pos(n + 1);
    int cur = 0;
    for (int v : order)
        if (v == 1 || heavy[parent[v]] != v)   // v starts a chain
            for (int u = v; u != 0; u = heavy[u]) head[u] = v, pos[u] = cur++;
    vector<int> t(2 * n);   // bottom-up segment tree for maximum
    for (int v = 1; v <= n; v++) t[n + pos[v]] = val[v];
    for (int i = n - 1; i > 0; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    auto update = [&](int p, int x) {
        for (t[p += n] = x; p > 1; p /= 2) t[p / 2] = max(t[p], t[p ^ 1]);
    };
    auto query = [&](int l, int r) {   // maximum of positions l..r
        int res = 0;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) res = max(res, t[l++]);
            if (r & 1) res = max(res, t[--r]);
        }
        return res;
    };
    while (q--) {
        int type, a, b;
        scanf("%d %d %d", &type, &a, &b);
        if (type == 1) {
            update(pos[a], b);
            continue;
        }
        int res = 0;
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) swap(a, b);
            res = max(res, query(pos[head[a]], pos[a]));
            a = parent[head[a]];
        }
        if (depth[a] > depth[b]) swap(a, b);
        res = max(res, query(pos[a], pos[b]));
        printf("%d\n", res);
    }
}
```

## Common mistakes
- Comparing the depths of $a$ and $b$ instead of the depths of their **heads** when deciding which one jumps.
- Forgetting the last piece on the common chain.
- Values stored on edges instead of nodes: store each edge at its lower node and leave out the LCA itself in the last piece.
- Recursive DFS for sizes on a long path; BFS order avoids it.

## Problems
- [Path Queries II](https://cses.fi/problemset/task/2134) Medium
- [Water Tree](https://codeforces.com/problemset/problem/343/D) Medium
- [Path Queries](https://cses.fi/problemset/task/1138) Easy
