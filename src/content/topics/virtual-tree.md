---
title: Virtual Tree
summary: Shrink a big tree to the k marked nodes and their LCAs, then solve each query in O(k log k).
---

Many problems ask several queries, each marking a small set of $k$ nodes in a big tree, with the total of all $k$ bounded (for example $\sum k \le 2 \cdot 10^5$). Running a full tree DP per query costs $O(n)$ each, which is too slow.

The **virtual tree** of the marked nodes keeps only the marked nodes and the LCAs of pairs of them. Every edge of it stands for a path of the original tree, and its length is the depth difference. It has fewer than $2k$ nodes, so a DP on it costs $O(k)$.

Building it, given entry times `tin[]` from a DFS and an `lca()` (see the LCA topic):

1. Sort the marked nodes by `tin`.
2. Add the LCA of every two neighbours in that order. This adds all the LCAs that are needed.
3. Sort again by `tin` and remove duplicates.
4. For each consecutive pair $(x, y)$ in this list, the parent of $y$ in the virtual tree is `lca(x, y)`.

```cpp
// needs tin[] (DFS entry time) and lca() from the LCA topic
vector<int> vt[N];                      // virtual tree: parent -> children

int build(vector<int> nodes) {          // returns the root of the virtual tree
    auto byTin = [](int a, int b) { return tin[a] < tin[b]; };
    sort(nodes.begin(), nodes.end(), byTin);
    int k = nodes.size();
    for (int i = 0; i + 1 < k; i++) nodes.push_back(lca(nodes[i], nodes[i + 1]));
    sort(nodes.begin(), nodes.end(), byTin);
    nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());
    for (int v : nodes) vt[v].clear();
    for (int i = 0; i + 1 < (int)nodes.size(); i++)
        vt[lca(nodes[i], nodes[i + 1])].push_back(nodes[i + 1]);
    return nodes[0];
}
// edge (p, c) in vt has length depth[c] - depth[p]; clear only these nodes between queries
```

## Problems
- [Kingdom and its Cities](https://codeforces.com/problemset/problem/613/D) Hard
- [Tree](https://codeforces.com/problemset/problem/1111/E) Hard
- [Treeland and Viruses](https://codeforces.com/problemset/problem/1320/E) Hard
