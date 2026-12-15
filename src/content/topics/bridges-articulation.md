---
title: Bridges & Articulation Points
summary: Find the edges and the nodes whose removal disconnects an undirected graph.
---

A **bridge** is an edge whose removal disconnects the graph; an **articulation point** (cut vertex) is a node whose removal does. They are the weak spots of a network: roads that must not close, cities that must not fall. One DFS finds all of them in $O(n + m)$.

## How it works

Run DFS and give each node its entry time $\mathit{tin}[u]$. Also compute $\mathit{low}[u]$: the smallest entry time that the subtree of $u$ can reach using tree edges down and **one** non-tree edge up. If the subtree below an edge cannot climb above that edge, the edge is the only connection, so it is a bridge.

```graph
node 1@0,0 2@0,2 3@1,1 4@2,1 5@3,0 6@3,2
edge 1-2 2-3 1-3 3-4 4-5 5-6 4-6
hl 3 4
hl2 3-4
cap The edge $3\text{-}4$ (red) is the only bridge. Nodes $3$ and $4$ (green) are articulation points: removing either one cuts the two triangles apart.
```

```array
node: 1 2 3 4 5 6
tin: 1 2 3 4 5 6
low: 1 1 1 4 4 4
hl 2:3 1:2
cap DFS from $1$ (order $1, 2, 3, 4, 5, 6$): $\mathit{low}[4] = 4 > \mathit{tin}[3] = 3$, so nothing below $4$ climbs above $3$: the edge $3\text{-}4$ is a bridge.
```

## Steps

### Entry times and low values
On entering $u$ set $\mathit{tin}[u] = \mathit{low}[u] = $ the next time. For a visited neighbour $v$ (a back edge) use $\mathit{low}[u] = \min(\mathit{low}[u], \mathit{tin}[v])$. After returning from a child $v$, use $\mathit{low}[u] = \min(\mathit{low}[u], \mathit{low}[v])$. Skip the edge you came in by, using its **edge id**, so that two parallel edges still count as a cycle. **Complexity:** $O(n + m)$.

### Bridge test
A tree edge $u \to v$ is a bridge exactly when $\mathit{low}[v] > \mathit{tin}[u]$.

```cpp
int n = 6;
vector<pair<int, int>> edges = {{1, 2}, {2, 3}, {1, 3}, {3, 4}, {4, 5}, {5, 6}, {4, 6}};
vector<vector<pair<int, int>>> adj(n + 1);   // (neighbour, edge id)
for (int i = 0; i < (int)edges.size(); i++) {
    auto [a, b] = edges[i];
    adj[a].push_back({b, i});
    adj[b].push_back({a, i});
}
vector<int> tin(n + 1, 0), low(n + 1, 0);
int timer = 0;
function<void(int, int)> dfs = [&](int u, int parentEdge) {
    tin[u] = low[u] = ++timer;
    for (auto [v, id] : adj[u]) {
        if (id == parentEdge) continue;
        if (tin[v]) low[u] = min(low[u], tin[v]);   // back edge
        else {
            dfs(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) cout << u << ' ' << v << '\n';   // 3 4
        }
    }
};
dfs(1, -1);
```

### Articulation point test
A node $u$ that is not the DFS root is an articulation point when some child $v$ has $\mathit{low}[v] \ge \mathit{tin}[u]$ (note $\ge$: removing $u$ itself cuts $v$ off). The root is an articulation point when it has at least $2$ children in the DFS tree.

## Example: Necessary Roads
**Problem.** A connected road network has $n$ cities and $m$ two-way roads. Print every road whose removal would make some city unreachable.

**Idea.** These are exactly the bridges. Run the DFS above from city $1$ and collect every tree edge with $\mathit{low}[v] > \mathit{tin}[u]$.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, int>>> adj;
vector<int> tin, low;
vector<pair<int, int>> bridges;
int timer = 0;

void dfs(int u, int parentEdge) {
    tin[u] = low[u] = ++timer;
    for (auto [v, id] : adj[u]) {
        if (id == parentEdge) continue;
        if (tin[v]) low[u] = min(low[u], tin[v]);
        else {
            dfs(v, id);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) bridges.push_back({u, v});
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }
    dfs(1, -1);
    cout << bridges.size() << '\n';
    for (auto [a, b] : bridges) cout << a << ' ' << b << '\n';
}
```

## Example: Necessary Cities
**Problem.** Same network; print every city whose removal (with its roads) would disconnect the others.

**Idea.** These are the articulation points. Same DFS, with the test $\mathit{low}[v] \ge \mathit{tin}[u]$ for non-root nodes and "at least two DFS children" for the root. A node can pass the test for several children, so mark it in an array instead of printing it each time.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> tin, low;
vector<bool> isCut;
int timer = 0;

void dfs(int u, int parent) {
    tin[u] = low[u] = ++timer;
    int children = 0;
    for (int v : adj[u]) {
        if (v == parent) continue;   // safe here: parallel edges do not change cut vertices
        if (tin[v]) low[u] = min(low[u], tin[v]);
        else {
            dfs(v, u);
            children++;
            low[u] = min(low[u], low[v]);
            if (parent != 0 && low[v] >= tin[u]) isCut[u] = true;
        }
    }
    if (parent == 0 && children >= 2) isCut[u] = true;
}

int main() {
    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
    isCut.assign(n + 1, false);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, 0);
    vector<int> cities;
    for (int u = 1; u <= n; u++)
        if (isCut[u]) cities.push_back(u);
    cout << cities.size() << '\n';
    for (int u : cities) cout << u << ' ';
    cout << '\n';
}
```

## Common mistakes
- Skipping the parent **node** when looking for bridges: with two parallel roads between $u$ and $v$, neither is a bridge, but this test reports one.
- Using $\ge$ for bridges or $>$ for articulation points; the two tests differ.
- Forgetting the special rule for the DFS root.
- Running only one DFS when the graph may be disconnected: start one from every unvisited node.

## Problems
- [Necessary Roads](https://cses.fi/problemset/task/2076) Medium
- [Necessary Cities](https://cses.fi/problemset/task/2077) Medium
- [Bertown roads](https://codeforces.com/problemset/problem/118/E) Medium
- [Flight Routes Check](https://cses.fi/problemset/task/1682) Medium
