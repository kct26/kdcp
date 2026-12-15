---
title: Centroid Decomposition
summary: Split a tree again and again at its centroid to handle all paths in O(n log n).
---

The **centroid** of a tree is a node whose removal leaves parts of size at most $n / 2$; every tree has one. **Centroid decomposition** removes the centroid, then does the same in every remaining part. Every path in the tree goes through the centroid of the first part that contains the whole path, so to count or check all $O(n^2)$ paths it is enough to look at paths **through the centroid** in each part.

## How it works

Each part is at most half as big as the one it came from, so the decomposition has only $O(\log n)$ levels, and every node belongs to $O(\log n)$ parts. Doing $O(\text{part size})$ work in each part costs $O(n \log n)$ in total.

```tree
(1 (2) (3 (4) (5 (6) (7))))
hl 3
cap Removing node $3$ leaves the parts $\{1, 2\}$, $\{4\}$ and $\{5, 6, 7\}$, all of size at most $7 / 2$: $3$ is the centroid.
```

## Steps

### Find the centroid
Compute subtree sizes inside the current part. A node $v$ is a centroid when every part left after removing it is at most half: its children's subtrees and the rest of the part, $\mathit{total} - \mathrm{size}[v]$. **Complexity:** $O(\text{part size})$.

### Decompose
Mark the centroid as removed, solve the paths through it, then repeat on each part that contains a neighbour of the centroid. **Complexity:** $O(\log n)$ levels.

### Paths through the centroid
Go through the centroid's neighbours one at a time. Collect the depths of the nodes in that neighbour's part and combine them with the depths from the parts already seen (a count array by depth, for example). Then add them to the seen data. Taking parts one at a time stops paths that start and end in the same part from being counted. **Complexity:** $O(\text{part size})$.

## Example: Finding a Centroid
**Problem.** Find a centroid of a tree with $n \le 2 \cdot 10^5$ nodes.

**Idea.** Root at $1$ and compute subtree sizes from a BFS order. For each node, the largest part after removing it is the larger of its biggest child subtree and $n - \mathrm{size}[v]$; print the first node where that is at most $n / 2$. $O(n)$.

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
    vector<int> order = {1}, parent(n + 1, 0), size(n + 1, 1);
    for (int i = 0; i < n; i++)
        for (int w : adj[order[i]])
            if (w != parent[order[i]]) parent[w] = order[i], order.push_back(w);
    for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
    for (int v = 1; v <= n; v++) {
        int biggest = n - size[v];
        for (int w : adj[v])
            if (w != parent[v]) biggest = max(biggest, size[w]);
        if (2 * biggest <= n) {
            printf("%d\n", v);
            return 0;
        }
    }
}
```

## Example: Fixed-Length Paths I
**Problem.** Count the paths with exactly $k$ edges in a tree with $n \le 2 \cdot 10^5$ nodes ($1 \le k \le n$).

**Idea.** Centroid decomposition. In a part with centroid $c$, keep `cnt[d]` = the number of nodes already seen at depth $d$ from $c$ (with `cnt[0] = 1` for $c$ itself). For each neighbour's part, every node at depth $d$ makes `cnt[k - d]` new paths; only after counting, add those depths to `cnt`. Depths above $k$ are not needed. Reset only the used entries of `cnt`. $O(n \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<char> removed(n + 1, 0);
    vector<int> size(n + 1), parent(n + 1);
    vector<long long> cnt(n + 1, 0);
    auto centroid = [&](int root) {
        vector<int> order = {root};
        parent[root] = 0;
        for (int i = 0; i < (int)order.size(); i++)
            for (int w : adj[order[i]])
                if (w != parent[order[i]] && !removed[w]) parent[w] = order[i], order.push_back(w);
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            size[v] = 1;
            for (int w : adj[v])
                if (w != parent[v] && !removed[w]) size[v] += size[w];
        }
        int total = order.size();
        for (int v : order) {
            int biggest = total - size[v];
            for (int w : adj[v])
                if (w != parent[v] && !removed[w]) biggest = max(biggest, size[w]);
            if (2 * biggest <= total) return v;
        }
        return root;
    };
    long long answer = 0;
    vector<int> todo = {1};
    while (!todo.empty()) {
        int c = centroid(todo.back());
        todo.pop_back();
        removed[c] = 1;
        cnt[0] = 1;
        int maxDepth = 0;
        for (int s : adj[c]) {
            if (removed[s]) continue;
            vector<int> depths;
            vector<array<int, 3>> st = {{s, c, 1}};   // node, parent, depth
            while (!st.empty()) {
                auto [v, p, d] = st.back();
                st.pop_back();
                if (d > k) continue;
                depths.push_back(d);
                for (int w : adj[v])
                    if (w != p && !removed[w]) st.push_back({w, v, d + 1});
            }
            for (int d : depths) answer += cnt[k - d];
            for (int d : depths) cnt[d]++, maxDepth = max(maxDepth, d);
            todo.push_back(s);
        }
        fill(cnt.begin(), cnt.begin() + maxDepth + 1, 0);
    }
    printf("%lld\n", answer);
}
```

## Common mistakes
- Forgetting to skip removed nodes, so a search leaks into other parts.
- Counting paths inside one neighbour's part twice: count a part against the earlier parts **before** adding it.
- Clearing the whole `cnt` array for every centroid ($O(n)$ each, $O(n^2)$ in total); clear only up to the largest depth used.
- Recursion three levels deep per node on a long path; use explicit stacks.

## Problems
- [Finding a Centroid](https://cses.fi/problemset/task/2079) Easy
- [Fixed-Length Paths I](https://cses.fi/problemset/task/2080) Medium
- [Fixed-Length Paths II](https://cses.fi/problemset/task/2081) Hard
- [Ciel the Commander](https://codeforces.com/problemset/problem/321/C) Medium
- [Xenia and Tree](https://codeforces.com/problemset/problem/342/E) Hard
