---
title: Strongly Connected Components
summary: Group the nodes of a directed graph that can reach each other, and get a DAG of groups.
---

In a directed graph, two nodes are in the same **strongly connected component** (SCC) if each can reach the other. Every cycle lies inside one SCC. If you shrink each SCC to a single node, the result has no cycles: it is a DAG called the **condensation**, and DAG techniques like topological DP work on it.

## How it works

**Kosaraju's algorithm** uses two DFS passes. The first pass records the nodes in order of finishing time. The node that finishes last lies in a "source" component that nothing outside it can reach in the reversed graph. So the second pass runs DFS on the **reversed** graph, starting from nodes in decreasing finishing time: each DFS stays inside exactly one SCC.

```graph
node 1@0,0 2@1,0 3@0.5,1 4@2,1 5@3,1 6@4,1
edge 1>2 2>3 3>1 3>4 4>5 5>4 5>6
hl 1 2 3 1>2 2>3 3>1
hl2 4 5 4>5 5>4
cap Three SCCs: $\{1, 2, 3\}$ (green), $\{4, 5\}$ (red) and $\{6\}$. Shrunk to single nodes they form the DAG $\{1, 2, 3\} \to \{4, 5\} \to \{6\}$.
```

## Steps

### First pass: finishing order
DFS the original graph from every unvisited node; append a node to `order` when its DFS call ends. **Complexity:** $O(n + m)$.

### Second pass: reversed graph
Go through `order` from the back. For each node without a component, run DFS on the reversed edges and give every node it reaches the same new component number. **Complexity:** $O(n + m)$.

```cpp
int n = 6;
vector<pair<int, int>> edges = {{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}, {5, 4}, {5, 6}};
vector<vector<int>> g(n + 1), rg(n + 1);
for (auto [a, b] : edges) g[a].push_back(b), rg[b].push_back(a);
vector<bool> vis(n + 1, false);
vector<int> order, comp(n + 1, -1);
function<void(int)> dfs1 = [&](int u) {
    vis[u] = true;
    for (int v : g[u])
        if (!vis[v]) dfs1(v);
    order.push_back(u);
};
function<void(int, int)> dfs2 = [&](int u, int c) {
    comp[u] = c;
    for (int v : rg[u])
        if (comp[v] == -1) dfs2(v, c);
};
for (int u = 1; u <= n; u++)
    if (!vis[u]) dfs1(u);
int k = 0;
for (int i = n - 1; i >= 0; i--)
    if (comp[order[i]] == -1) dfs2(order[i], k++);
cout << k << '\n';                                    // 3
for (int u = 1; u <= n; u++) cout << comp[u] << ' ';   // 0 0 0 1 1 2
```

### Build the condensation
For every edge $a \to b$ with `comp[a] != comp[b]`, add the edge `comp[a] -> comp[b]`. Kosaraju numbers the components in topological order, so every such edge goes from a smaller number to a larger one. **Complexity:** $O(n + m)$.

## Example: Planets and Kingdoms
**Problem.** $n$ planets and $m$ one-way teleporters. Two planets are in the same kingdom if you can travel from each to the other. Number the kingdoms and print each planet's kingdom.

**Idea.** The kingdoms are exactly the SCCs. Run Kosaraju and print `comp[u] + 1`.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> g, rg;
vector<bool> vis;
vector<int> order, comp;

void dfs1(int u) {
    vis[u] = true;
    for (int v : g[u])
        if (!vis[v]) dfs1(v);
    order.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : rg[u])
        if (comp[v] == -1) dfs2(v, c);
}

int main() {
    int n, m;
    cin >> n >> m;
    g.resize(n + 1);
    rg.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        rg[b].push_back(a);
    }
    vis.assign(n + 1, false);
    comp.assign(n + 1, -1);
    for (int u = 1; u <= n; u++)
        if (!vis[u]) dfs1(u);
    int k = 0;
    for (int i = n - 1; i >= 0; i--)
        if (comp[order[i]] == -1) dfs2(order[i], k++);
    cout << k << '\n';
    for (int u = 1; u <= n; u++) cout << comp[u] + 1 << ' ';
    cout << '\n';
}
```

## Example: Coin Collector
**Problem.** $n$ rooms, each with $k_i$ coins, and $m$ one-way tunnels. Start in any room, walk through tunnels as long as you like, and collect the coins of every room you enter. What is the most coins you can collect?

**Idea.** Inside one SCC you can visit every room and come back, so you collect all its coins. Shrink each SCC to one node worth the sum of its coins. The condensation is a DAG, so `best[c]` = coins of $c$ + the largest `best` of a component it points to. Components come in topological order, so compute `best` from the last component to the first.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> g, rg;
vector<bool> vis;
vector<int> order, comp;

void dfs1(int u) {
    vis[u] = true;
    for (int v : g[u])
        if (!vis[v]) dfs1(v);
    order.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : rg[u])
        if (comp[v] == -1) dfs2(v, c);
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> coins(n + 1);
    for (int u = 1; u <= n; u++) cin >> coins[u];
    g.resize(n + 1);
    rg.resize(n + 1);
    vector<pair<int, int>> edges(m);
    for (auto& [a, b] : edges) {
        cin >> a >> b;
        g[a].push_back(b);
        rg[b].push_back(a);
    }
    vis.assign(n + 1, false);
    comp.assign(n + 1, -1);
    for (int u = 1; u <= n; u++)
        if (!vis[u]) dfs1(u);
    int k = 0;
    for (int i = n - 1; i >= 0; i--)
        if (comp[order[i]] == -1) dfs2(order[i], k++);

    vector<long long> sum(k, 0), best(k, 0);
    vector<vector<int>> dag(k);
    for (int u = 1; u <= n; u++) sum[comp[u]] += coins[u];
    for (auto [a, b] : edges)
        if (comp[a] != comp[b]) dag[comp[a]].push_back(comp[b]);
    long long answer = 0;
    for (int c = k - 1; c >= 0; c--) {   // edges go from smaller to larger numbers
        long long next = 0;
        for (int d : dag[c]) next = max(next, best[d]);
        best[c] = sum[c] + next;
        answer = max(answer, best[c]);
    }
    cout << answer << '\n';
}
```

## Common mistakes
- Running the second pass on the original graph instead of the reversed one.
- Going through `order` from the front instead of from the back.
- Treating an undirected graph like a directed one: there, components are found with a single DFS.
- Summing coins with `int`; the total can exceed $2^{31}$.

## Problems
- [Flight Routes Check](https://cses.fi/problemset/task/1682) Easy
- [Planets and Kingdoms](https://cses.fi/problemset/task/1683) Easy
- [Checkposts](https://codeforces.com/problemset/problem/427/C) Medium
- [Coin Collector](https://cses.fi/problemset/task/1686) Medium
