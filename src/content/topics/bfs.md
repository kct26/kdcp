---
title: BFS
summary: Shortest paths in unweighted graphs, found layer by layer.
---

**Breadth-first search** (BFS) visits the nodes in order of their distance from the start: first the start, then all nodes one edge away, then two edges away, and so on. So the first time BFS reaches a node, it has found a shortest path to it. Use it for shortest paths when every edge has the same length, including moves on a grid.

## How it works

Keep a queue. Put the start in it with distance $0$. Take the front node and give each unvisited neighbour the distance plus one, then push it to the back. Because the queue holds nodes in order of distance, the layers are handled one after another.

```graph
node 1@0,1 2@1,0 3@1,2 4@2,1 5@3,1
edge 1-2 1-3 2-4 3-4 4-5
hl 1
cap From node $1$: layer $0$ is $\{1\}$, layer $1$ is $\{2, 3\}$, layer $2$ is $\{4\}$, layer $3$ is $\{5\}$. The distance of a node is its layer.
```

## Steps

### Distances with a queue
Set every distance to $-1$ (not reached). Push the start with distance $0$; then pop nodes and push their unreached neighbours. **Complexity:** $O(n + m)$.

```cpp
int n = 5;
vector<vector<int>> adj = {{}, {2, 3}, {1, 4}, {1, 4}, {2, 3, 5}, {4}};
vector<int> dist(n + 1, -1);
queue<int> q;
dist[1] = 0;
q.push(1);
while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : adj[u])
        if (dist[v] == -1) {
            dist[v] = dist[u] + 1;
            q.push(v);
        }
}
for (int u = 1; u <= n; u++) cout << dist[u] << ' ';   // 0 1 1 2 3
```

### Rebuild the path
When `v` is reached from `u`, store `parent[v] = u`. Walk the parents back from the target to the start and reverse the list. **Complexity:** $O(\text{path length})$.

### Many sources
To get the distance to the **nearest** of several sources, push all of them with distance $0$ before starting. Nothing else changes. **Complexity:** $O(n + m)$.

```cpp
int n = 7;   // a path 0 - 1 - 2 - 3 - 4 - 5 - 6, sources 0 and 5
vector<int> dist(n, -1);
queue<int> q;
for (int s : {0, 5}) dist[s] = 0, q.push(s);
while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : {u - 1, u + 1})
        if (v >= 0 && v < n && dist[v] == -1) dist[v] = dist[u] + 1, q.push(v);
}
for (int d : dist) cout << d << ' ';   // 0 1 2 2 1 0 1
```

### 0-1 BFS
If every edge weighs $0$ or $1$, use a deque: a node reached by a $0$-edge goes to the **front**, by a $1$-edge to the **back**. The deque stays sorted by distance, like a BFS queue. **Complexity:** $O(n + m)$.

```cpp
int n = 4;
vector<vector<pair<int, int>>> adj(n);   // (neighbour, weight 0 or 1)
auto add = [&](int a, int b, int w) { adj[a].push_back({b, w}); adj[b].push_back({a, w}); };
add(0, 1, 1); add(0, 2, 0); add(2, 1, 0); add(1, 3, 1);
vector<int> dist(n, INT_MAX);
deque<int> dq;
dist[0] = 0;
dq.push_back(0);
while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();
    for (auto [v, w] : adj[u])
        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            if (w == 0) dq.push_front(v);
            else dq.push_back(v);
        }
}
for (int d : dist) cout << d << ' ';   // 0 0 0 1
```

## Example: Message Route
**Problem.** $n$ computers and $m$ two-way connections. Find a route from computer $1$ to computer $n$ through as few computers as possible, or print IMPOSSIBLE.

**Idea.** All connections cost the same, so BFS from $1$ gives the shortest route. Store the parent of every node, then walk back from $n$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> dist(n + 1, -1), parent(n + 1, 0);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
            }
    }
    if (dist[n] == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> path;
    for (int v = n; v != 1; v = parent[v]) path.push_back(v);
    path.push_back(1);
    reverse(path.begin(), path.end());
    cout << path.size() << '\n';
    for (int v : path) cout << v << ' ';
    cout << '\n';
}
```

## Example: Labyrinth
**Problem.** A grid has walls `#`, floor `.`, a start `A` and an end `B`. You move up, down, left or right. Print a shortest path from `A` to `B` as letters `U`, `D`, `L`, `R`, or NO.

**Idea.** Each floor cell is a node with up to $4$ neighbours. BFS from `A`, and for each cell remember **which move** entered it. From `B`, undo those moves back to `A` and reverse the letters. $O(nm)$.

```array
# # # # #
# A . . #
# # # . #
# B . . #
# # # # #
hl 1:2 1:3 2:3 3:3 3:2
cap A shortest path from $A$ to $B$: `RRDDLL`, length $6$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (auto& row : g) cin >> row;
    int ar = 0, ac = 0, br = 0, bc = 0;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < m; c++) {
            if (g[r][c] == 'A') ar = r, ac = c;
            if (g[r][c] == 'B') br = r, bc = c;
        }
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    string letter = "UDLR";
    vector<vector<int>> how(n, vector<int>(m, -1));   // the move that entered the cell
    vector<vector<bool>> seen(n, vector<bool>(m, false));
    queue<pair<int, int>> q;
    seen[ar][ac] = true;
    q.push({ar, ac});
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m || g[nr][nc] == '#' || seen[nr][nc]) continue;
            seen[nr][nc] = true;
            how[nr][nc] = k;
            q.push({nr, nc});
        }
    }
    if (!seen[br][bc]) {
        cout << "NO\n";
        return 0;
    }
    string path;
    for (int r = br, c = bc; r != ar || c != ac;) {
        int k = how[r][c];
        path += letter[k];
        r -= dr[k];
        c -= dc[k];
    }
    reverse(path.begin(), path.end());
    cout << "YES\n" << path.size() << '\n' << path << '\n';
}
```

## Common mistakes
- Marking a node visited when it is popped instead of when it is pushed: it can be pushed many times.
- Using BFS for shortest paths when edges have different weights; that needs Dijkstra (or 0-1 BFS for weights $0$ and $1$).
- On grids, forgetting the bounds check before reading `g[nr][nc]`.
- Forgetting to reverse the path after walking the parents back.

## Problems
- [Message Route](https://cses.fi/problemset/task/1667) Easy
- [Labyrinth](https://cses.fi/problemset/task/1193) Easy
- [Monsters](https://cses.fi/problemset/task/1194) Medium
- [Single Source Shortest Path](https://open.kattis.com/problems/shortestpath1) Easy
