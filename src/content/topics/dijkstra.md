---
title: Dijkstra with a Heap
summary: Shortest paths from one node when every edge weight is non-negative.
---

**Dijkstra's algorithm** finds the shortest distance from one start node to every other node, when edges have lengths that are $\ge 0$. It is BFS for weighted graphs: instead of a queue it uses a min-heap, so it always continues from the closest node that is not finished yet.

## How it works

Every node gets a tentative distance, $\infty$ at first and $0$ for the start. Repeatedly take the unfinished node $u$ with the smallest distance: no shorter way to $u$ can appear later, because every other route would pass through a node that is already at least as far, and edges are never negative. Then **relax** each edge $u \to v$ with length $w$: if `dist[u] + w < dist[v]`, lower `dist[v]`.

```graph
node 1@0,1 2@2,0 3@1,2 4@3,1
edge 1>2:4 1>3:1 3>2:2 2>4:1 3>4:5
hl 1>3 3>2 2>4
cap From node $1$: node $3$ is finished first ($1$), then node $2$ via $3$ ($1 + 2 = 3$, better than the direct $4$), then node $4$ ($3 + 1 = 4$). Green edges form the shortest paths.
```

## Steps

### Heap of `(distance, node)`
Use `priority_queue` with `greater<>` so the smallest distance is on top. Push `(0, start)`. **Complexity:** $O(\log m)$ per push and pop.

### Skip stale entries
A node can be pushed several times with different distances. When a popped distance is larger than the stored `dist[u]`, that entry is out of date: skip it.

### Relax the edges
For each edge `u -> v` of length `w`, if `dist[u] + w < dist[v]`, update `dist[v]` and push the new pair. **Complexity:** $O((n + m) \log m)$ in total.

```cpp
int n = 4;
vector<vector<pair<int, long long>>> adj(n + 1);   // (to, length)
adj[1] = {{2, 4}, {3, 1}};
adj[3] = {{2, 2}, {4, 5}};
adj[2] = {{4, 1}};
vector<long long> dist(n + 1, LLONG_MAX);
priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
dist[1] = 0;
pq.push({0, 1});
while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u]) continue;   // stale entry
    for (auto [v, w] : adj[u])
        if (d + w < dist[v]) {
            dist[v] = d + w;
            pq.push({dist[v], v});
        }
}
for (int u = 1; u <= n; u++) cout << dist[u] << ' ';   // 0 3 1 4
```

### Other shortest path algorithms
With **negative** edges Dijkstra can be wrong; use Bellman-Ford, which relaxes every edge $n - 1$ times, $O(nm)$. For the distance between **every pair** of nodes in a small graph ($n \le 500$), use Floyd-Warshall, $O(n^3)$.

```cpp
const long long INF = 1e18;
int n = 4;
vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
for (int i = 1; i <= n; i++) d[i][i] = 0;
d[1][2] = 4; d[1][3] = 1; d[3][2] = 2; d[2][4] = 1; d[3][4] = 5;
for (int k = 1; k <= n; k++)   // k: the middle node, loop it outside
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
cout << d[1][4] << ' ' << d[3][4] << '\n';   // 4 3
```

## Example: Shortest Routes I
**Problem.** $n$ cities and $m$ one-way flights with prices. Print the cheapest price from city $1$ to every city.

**Idea.** Prices are non-negative, so this is exactly Dijkstra from node $1$. Use `long long`: a route can cost up to about $10^{9} \cdot 10^5$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    vector<long long> dist(n + 1, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }
    for (int u = 1; u <= n; u++) cout << dist[u] << ' ';
    cout << '\n';
}
```

## Example: Flight Discount
**Problem.** Find the cheapest route from city $1$ to city $n$, if you have one coupon that halves the price of one flight (rounded down).

**Idea.** The best next move depends on whether the coupon is still unused, so put that into the node: run Dijkstra on states `(u, used)`. From `(u, 0)` you can fly to `(v, 0)` for $w$, or use the coupon and go to `(v, 1)` for $\left\lfloor \dfrac{w}{2} \right\rfloor$; from `(u, 1)` only to `(v, 1)` for $w$. The answer is the distance of `(n, 1)`. Twice as many nodes, same algorithm.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    vector<array<long long, 2>> dist(n + 1, {LLONG_MAX, LLONG_MAX});
    priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});
    auto relax = [&](int v, int used, long long d) {
        if (d < dist[v][used]) {
            dist[v][used] = d;
            pq.push({d, v, used});
        }
    };
    while (!pq.empty()) {
        auto [d, u, used] = pq.top();
        pq.pop();
        if (d != dist[u][used]) continue;
        for (auto [v, w] : adj[u]) {
            relax(v, used, d + w);                  // pay full price
            if (!used) relax(v, 1, d + w / 2);      // use the coupon now
        }
    }
    cout << dist[n][1] << '\n';
}
```

## Common mistakes
- Using Dijkstra with negative edges.
- Not skipping stale heap entries: correct, but it can become very slow.
- `int` distances that overflow; use `long long` and a large `INF`.
- A max-heap by mistake: `priority_queue` without `greater<>` pops the largest distance first.

## Problems
- [Shortest Routes I](https://cses.fi/problemset/task/1671) Easy
- [Shortest Routes II](https://cses.fi/problemset/task/1672) Easy
- [Flight Discount](https://cses.fi/problemset/task/1195) Medium
- [Investigation](https://cses.fi/problemset/task/1202) Medium
- [Flight Routes](https://cses.fi/problemset/task/1196) Hard
- [Dijkstra?](https://codeforces.com/problemset/problem/20/C) Easy
