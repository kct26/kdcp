---
title: Virtual Tree
summary: Shrink a big tree to the k marked nodes and their LCAs, then solve each query in O(k log k).
---

Some problems ask many queries on one big tree, each about a small set of $k$ **marked** nodes, with the sum of all $k$ limited. Running a tree DP over all $n$ nodes per query is too slow. The **virtual tree** (or auxiliary tree) keeps only the marked nodes and the LCAs of pairs of them, with an edge where the big tree has a path. It has fewer than $2k$ nodes and keeps all the branching that matters.

## How it works

Sort the marked nodes by DFS entry time $\mathit{tin}$. The LCAs of **neighbouring** nodes in this order are all the LCAs needed. Add them, sort again and remove duplicates: in this list the virtual parent of each node (except the first, the root) is $\mathrm{lca}$ of it and the node before it.

```tree
(1 (2 (4 (8) (9)) (5)) (3 (6) (7 (10))))
hl 8 9 10
hl2 1 4
cap Marked nodes $8, 9, 10$ (green) and the LCAs they need, $4$ and $1$ (red). The virtual tree is $1 \to 4 \to 8$, $4 \to 9$ and $1 \to 10$.
```

## Steps

### Prepare the big tree
Compute $\mathit{tin}$, depths and an LCA structure (binary lifting) once. **Complexity:** $O(n \log n)$.

### Build the virtual tree
Sort the $k$ nodes by $\mathit{tin}$, add the LCA of each neighbouring pair, sort again, remove duplicates. The parent of `nodes[i]` is `lca(nodes[i-1], nodes[i])`. **Complexity:** $O(k \log n)$.

### DP on the virtual tree
In decreasing $\mathit{tin}$ order every node comes after all its virtual children, so a DP can pass values to the parent like a normal tree DP. An edge of the virtual tree stands for a whole path in the big tree, whose length is the difference of depths. Clear only the values of the nodes used. **Complexity:** $O(k)$.

## Example: Kingdom and its Cities
**Problem.** A tree of $n \le 10^5$ cities. Each of $q$ plans marks $k$ important cities (sum of $k$ at most $10^5$). Barbarians capture non-important cities; find the fewest captures that separate all important cities from each other, or $-1$ if impossible.

**Idea.** If an important city's parent is also important, they cannot be separated: $-1$. Otherwise build the virtual tree and go from the leaves up, counting for each node how many children still have an **unseparated** important city below them.
- An important node must cut every such child: add that count to the answer; it is now unseparated itself.
- A non-important node with two or more such children is captured: add $1$, nothing goes up.
- With exactly one such child, it passes it up.

A cut always has a non-important city to use, because no two important cities are adjacent.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    const int LOG = 17;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 1));
    vector<int> tin(n + 1), depth(n + 1, 0), parent(n + 1, 0), st = {1};
    int timer = 0;
    while (!st.empty()) {   // DFS order without recursion
        int v = st.back();
        st.pop_back();
        tin[v] = timer++;
        for (int w : adj[v])
            if (w != parent[v]) parent[w] = up[0][w] = v, depth[w] = depth[v] + 1, st.push_back(w);
    }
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
    auto byTin = [&](int a, int b) { return tin[a] < tin[b]; };
    vector<char> important(n + 1, 0), carry(n + 1, 0);
    vector<int> below(n + 1, 0);   // children that carry an unseparated important city
    int q;
    scanf("%d", &q);
    while (q--) {
        int k;
        scanf("%d", &k);
        vector<int> a(k);
        for (int& x : a) scanf("%d", &x), important[x] = 1;
        bool impossible = false;
        for (int x : a)
            if (x != 1 && important[parent[x]]) impossible = true;
        if (impossible) {
            puts("-1");
        } else {
            sort(a.begin(), a.end(), byTin);
            vector<int> nodes = a;
            for (int i = 0; i + 1 < k; i++) nodes.push_back(lca(a[i], a[i + 1]));
            sort(nodes.begin(), nodes.end(), byTin);
            nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
            for (int v : nodes) below[v] = 0;
            long long answer = 0;
            for (int i = (int)nodes.size() - 1; i >= 0; i--) {   // children before parents
                int v = nodes[i];
                if (important[v]) answer += below[v], carry[v] = 1;
                else if (below[v] >= 2) answer++, carry[v] = 0;
                else carry[v] = (below[v] == 1);
                if (i > 0) below[lca(nodes[i - 1], v)] += carry[v];
            }
            printf("%lld\n", answer);
        }
        for (int x : a) important[x] = 0;
    }
}
```

## Common mistakes
- Adding the LCAs of all pairs instead of neighbouring pairs in $\mathit{tin}$ order ($O(k^2)$ instead of $O(k)$).
- Forgetting to sort and remove duplicates after adding the LCAs.
- Clearing arrays of size $n$ for every query, which makes it $O(nq)$; clear only the nodes used.
- Forgetting that a virtual edge is a path: if the DP needs its length, use the depth difference.

## Problems
- [Kingdom and its Cities](https://codeforces.com/problemset/problem/613/D) Hard
- [Tree](https://codeforces.com/problemset/problem/1111/E) Hard
- [Treeland and Viruses](https://codeforces.com/problemset/problem/1320/E) Hard
