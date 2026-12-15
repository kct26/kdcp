---
title: Max Flow & Min Cut
summary: Dinic's algorithm, the max-flow min-cut theorem, and matching as a special case of flow.
---

A **flow network** is a directed graph where each edge has a capacity, with a source $s$ and a sink $t$. A **flow** sends some amount along each edge, never more than its capacity, and everything that enters a node (other than $s$ and $t$) also leaves it. The **maximum flow** is the most that can go from $s$ to $t$. Many problems that do not look like flow are flow in disguise: matchings, disjoint paths and cuts.

## How it works

Keep a **residual graph**: an edge with capacity $c$ that carries $f$ can still take $c - f$ forward, and its reverse edge can take $f$ back, which lets the algorithm undo earlier choices. While there is a path from $s$ to $t$ with free capacity (an augmenting path), push flow along it.

The **max-flow min-cut theorem**: the maximum flow equals the smallest total capacity of edges whose removal disconnects $t$ from $s$. After the algorithm ends, the nodes still reachable from $s$ in the residual graph form one side of such a minimum cut.

```graph
node 1@0,1 2@1,0 3@1,2 4@2,1
edge 1>2:3 2>4:2 1>3:4 3>4:5 4>1:3
hl 2>4 1>3
cap Maximum flow from $1$ to $4$ is $6$: $2$ along $1 \to 2 \to 4$ and $4$ along $1 \to 3 \to 4$. The red edges $2 \to 4$ and $1 \to 3$ are a minimum cut, also $2 + 4 = 6$.
```

## Steps

### Build the graph
Store every edge together with its reverse edge (capacity $0$) next to it in one list, so that edge `id ^ 1` is the reverse of edge `id`.

### BFS levels
Find the distance (level) of every node from $s$, using only edges with free capacity. If $t$ cannot be reached, the flow is maximum. **Complexity:** $O(m)$.

### Blocking flow by DFS
Push flow from $s$ only along edges that go from one level to the next, until no such path is left. A pointer per node skips edges that are already used up. Then repeat from the BFS. **Complexity:** $O(n^2 m)$ in total for Dinic's algorithm, and much faster in practice.

### Bipartite matching
Add an edge of capacity $1$ from $s$ to every left node, from every left node to the right nodes it may be paired with, and from every right node to $t$. The maximum flow is the size of the largest matching; the used middle edges are the pairs. **Complexity:** $O(m \sqrt{n})$ with Dinic.

## Example: Download Speed
**Problem.** $n \le 500$ computers and $m \le 1000$ one-way connections with speeds. What is the largest speed at which computer $1$ can send data to computer $n$?

**Idea.** Exactly the maximum flow from $1$ to $n$; capacities reach $10^9$, so use `long long`.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to;
        long long cap;
    };
    vector<Edge> e;
    vector<vector<int>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void addEdge(int a, int b, long long c) {
        g[a].push_back(e.size()), e.push_back({b, c});
        g[b].push_back(e.size()), e.push_back({a, 0});   // reverse edge
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int id : g[v])
                if (e[id].cap > 0 && level[e[id].to] < 0) level[e[id].to] = level[v] + 1, q.push(e[id].to);
        }
        return level[t] >= 0;
    }
    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int& i = it[v]; i < (int)g[v].size(); i++) {
            int id = g[v][i], to = e[id].to;
            if (e[id].cap > 0 && level[to] == level[v] + 1) {
                long long d = dfs(to, t, min(f, e[id].cap));
                if (d > 0) {
                    e[id].cap -= d;
                    e[id ^ 1].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (long long f = dfs(s, t, LLONG_MAX)) flow += f;
        }
        return flow;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    Dinic d(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        d.addEdge(a, b, c);
    }
    cout << d.maxflow(1, n) << '\n';
}
```

## Example: School Dance
**Problem.** $n$ boys and $m$ girls ($n, m \le 500$) and $k \le 1000$ pairs who are willing to dance together. Form as many dance pairs as possible (everyone dances at most once) and print them.

**Idea.** Bipartite matching as flow: source $\to$ each boy, boy $\to$ girl for each allowed pair, each girl $\to$ sink, all with capacity $1$. A boy–girl edge whose capacity dropped to $0$ carries flow, so that pair dances.

```graph
node s@0,1 b1@1,0 b2@1,1 b3@1,2 g1@2,0.5 g2@2,1.5 t@3,1
edge s>b1 s>b2 s>b3 b1>g1 b1>g2 b2>g1 b3>g1 g1>t g2>t
hl b1>g2 b2>g1
cap Every edge has capacity $1$. A maximum matching (red) has $2$ pairs: boy $1$ with girl $2$, boy $2$ with girl $1$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to;
        long long cap;
    };
    vector<Edge> e;
    vector<vector<int>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void addEdge(int a, int b, long long c) {
        g[a].push_back(e.size()), e.push_back({b, c});
        g[b].push_back(e.size()), e.push_back({a, 0});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int id : g[v])
                if (e[id].cap > 0 && level[e[id].to] < 0) level[e[id].to] = level[v] + 1, q.push(e[id].to);
        }
        return level[t] >= 0;
    }
    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int& i = it[v]; i < (int)g[v].size(); i++) {
            int id = g[v][i], to = e[id].to;
            if (e[id].cap > 0 && level[to] == level[v] + 1) {
                long long d = dfs(to, t, min(f, e[id].cap));
                if (d > 0) {
                    e[id].cap -= d;
                    e[id ^ 1].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (long long f = dfs(s, t, LLONG_MAX)) flow += f;
        }
        return flow;
    }
};

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    int s = 0, t = n + m + 1;   // boys 1..n, girls n+1..n+m
    Dinic d(n + m + 2);
    for (int b = 1; b <= n; b++) d.addEdge(s, b, 1);
    for (int g = 1; g <= m; g++) d.addEdge(n + g, t, 1);
    vector<array<int, 3>> pairs;   // boy, girl, edge id
    for (int i = 0; i < k; i++) {
        int b, g;
        cin >> b >> g;
        pairs.push_back({b, g, (int)d.e.size()});
        d.addEdge(b, n + g, 1);
    }
    cout << d.maxflow(s, t) << '\n';
    for (auto [b, g, id] : pairs)
        if (d.e[id].cap == 0) cout << b << ' ' << g << '\n';
}
```

## Common mistakes
- Forgetting the reverse edges, or storing them where `id ^ 1` does not find them.
- `int` capacities when the total flow can exceed $2^{31}$.
- Rebuilding the graph without clearing the old edges.
- For an undirected edge, adding one directed edge: give both directions capacity $c$ (the reverse edge may use the same slot with capacity $c$).

## Problems
- [Download Speed](https://cses.fi/problemset/task/1694) Easy
- [Police Chase](https://cses.fi/problemset/task/1695) Medium
- [School Dance](https://cses.fi/problemset/task/1696) Medium
- [Maximum Flow](https://open.kattis.com/problems/maxflow) Medium
- [Minimum Cut](https://open.kattis.com/problems/mincut) Medium
- [Soldier and Traveling](https://codeforces.com/problemset/problem/546/E) Medium
- [Distinct Routes](https://cses.fi/problemset/task/1711) Hard
