---
title: Graphs & DFS
summary: Store a graph as adjacency lists and explore it depth-first.
---

A **graph** is a set of nodes joined by edges: cities and roads, people and friendships, cells of a grid. Store it as **adjacency lists**: for each node, the list of its neighbours. **Depth-first search** (DFS) walks as deep as it can along unvisited neighbours and backs up only when it is stuck. It finds connected components, cycles, two-colourings and values on trees.

## How it works

DFS from a node marks it visited, then calls itself on every neighbour that is not visited yet. Each node is entered once and each edge is looked at twice (once from each end), so it runs in $O(n + m)$ for $n$ nodes and $m$ edges.

```graph
node 1@0,0 2@1,0 3@0,1 4@1,1 5@3,0 6@3,1
edge 1-2 1-3 2-4 3-4 5-6
hl 1 2 3 4 1-2 2-4 3-4
cap DFS from node $1$ visits $1, 2, 4, 3$ (green edges are the ones it walks along). Nodes $5$ and $6$ are not reachable: they form a second **connected component**.
```

## Steps

### Adjacency lists
`adj[u]` holds the neighbours of `u`. For an undirected edge add both directions; for a weighted graph store pairs `(neighbour, weight)`. **Complexity:** $O(n + m)$ memory.

```cpp
int n = 6;
vector<pair<int, int>> edges = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {5, 6}};
vector<vector<int>> adj(n + 1);
for (auto [a, b] : edges) {
    adj[a].push_back(b);
    adj[b].push_back(a);
}
for (int v : adj[4]) cout << v << ' ';   // 2 3
```

### DFS and connected components
Start a DFS from every node that is still unvisited; each start finds one new component. **Complexity:** $O(n + m)$.

```cpp
int n = 6;
vector<vector<int>> adj = {{}, {2, 3}, {1, 4}, {1, 4}, {2, 3}, {6}, {5}};
vector<bool> vis(n + 1, false);
function<void(int)> dfs = [&](int u) {
    vis[u] = true;
    cout << u << ' ';
    for (int v : adj[u])
        if (!vis[v]) dfs(v);
};
int components = 0;
for (int u = 1; u <= n; u++)
    if (!vis[u]) components++, dfs(u);   // prints 1 2 4 3 5 6
cout << '\n' << components << '\n';      // 2
```

### Cycle in a directed graph
Colour nodes: $0$ = not visited, $1$ = on the current DFS path, $2$ = finished. An edge to a node with colour $1$ goes back into the current path, so it closes a cycle. **Complexity:** $O(n + m)$.

```cpp
int n = 3;
vector<vector<int>> adj = {{}, {2}, {3}, {1}};   // 1 -> 2 -> 3 -> 1
vector<int> color(n + 1, 0);
bool cycle = false;
function<void(int)> dfs = [&](int u) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) cycle = true;          // back to the current path
        else if (color[v] == 0) dfs(v);
    }
    color[u] = 2;
};
for (int u = 1; u <= n; u++)
    if (color[u] == 0) dfs(u);
cout << cycle << '\n';   // 1
```

### Two-colouring
A graph is **bipartite** if its nodes can be coloured with two colours so that every edge joins different colours. Give the start node colour $1$ and each neighbour the other colour; a neighbour that already has the same colour means it is impossible. **Complexity:** $O(n + m)$.

## Example: Building Roads
**Problem.** There are $n$ cities and $m$ roads. Add as few roads as possible so that every city can reach every other, and print them.

**Idea.** Count the connected components with DFS. If there are $k$ components, $k - 1$ new roads are needed and enough: join one city of each component to one city of the next component.

```graph
node 1@0,0 2@1,0 3@2,0 4@3,0
edge 1-2 3-4 2-3
hl 2-3
cap Components $\{1, 2\}$ and $\{3, 4\}$: one new road (green) joins them. Any city of each component would do.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<bool> vis;

void dfs(int u) {
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v]) dfs(v);
}

int main() {
    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    vis.assign(n + 1, false);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> leaders;   // one node from each component
    for (int u = 1; u <= n; u++)
        if (!vis[u]) {
            leaders.push_back(u);
            dfs(u);
        }
    cout << leaders.size() - 1 << '\n';
    for (int i = 1; i < (int)leaders.size(); i++) cout << leaders[i - 1] << ' ' << leaders[i] << '\n';
}
```

## Example: Building Teams
**Problem.** $n$ pupils and $m$ friendships. Split the pupils into two teams so that no two friends are in the same team, or say IMPOSSIBLE.

**Idea.** This asks whether the graph is bipartite. Two-colour every component with DFS. An edge whose two ends get the same colour means an odd cycle, and then no split exists.

```graph
node 1@0,0 2@1,0 3@1,1 4@0,1 5@2,0
edge 1-2 2-3 3-4 4-1 2-5
hl 1 3 5
cap Colouring: team $1$ = $\{1, 3, 5\}$ (green), team $2$ = $\{2, 4\}$. Every edge joins the two teams.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> team;
bool ok = true;

void dfs(int u, int t) {
    team[u] = t;
    for (int v : adj[u]) {
        if (team[v] == 0) dfs(v, 3 - t);
        else if (team[v] == t) ok = false;
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    team.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int u = 1; u <= n; u++)
        if (team[u] == 0) dfs(u, 1);
    if (!ok) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (int u = 1; u <= n; u++) cout << team[u] << ' ';
    cout << '\n';
}
```

## Common mistakes
- Adding only one direction of an undirected edge.
- Forgetting to start a DFS from every unvisited node, so only one component is handled.
- In directed cycle detection, treating any visited neighbour as a cycle; only colour $1$ (on the current path) is.
- Recursion depth: a path of $10^6$ nodes can overflow the stack; use an explicit stack or BFS when the limits are that big.

## Problems
- [Counting Rooms](https://cses.fi/problemset/task/1192) Easy
- [Building Roads](https://cses.fi/problemset/task/1666) Easy
- [Building Teams](https://cses.fi/problemset/task/1668) Easy
- [Round Trip](https://cses.fi/problemset/task/1669) Medium
- [Subordinates](https://cses.fi/problemset/task/1674) Easy
- [Tree Diameter](https://cses.fi/problemset/task/1131) Medium
