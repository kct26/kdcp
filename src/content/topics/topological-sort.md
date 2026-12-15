---
title: Topological Sort
summary: Order the nodes of a DAG so that every edge points forward, then run DP in that order.
---

A **topological order** of a directed graph lists the nodes so that every edge $u \to v$ has $u$ before $v$: like doing courses only after their prerequisites. It exists exactly when the graph has no cycle; such a graph is a **DAG** (directed acyclic graph). With the order in hand, many problems become a simple DP: counting paths, longest path, earliest finish time.

## How it works

A node with no incoming edges (**in-degree** $0$) can go first. Remove it with its edges; this may give other nodes in-degree $0$. Repeat. If at some point no node has in-degree $0$ but nodes are left, those nodes contain a cycle.

```graph
node 1@0,1 2@1,0 3@1,2 4@2,1 5@3,1
edge 1>2 1>3 2>4 3>4 4>5
hl 1
cap Only node $1$ has in-degree $0$ at first. After removing it, $2$ and $3$ do; then $4$; then $5$. One order is $1, 2, 3, 4, 5$.
```

## Steps

### Kahn's algorithm
Count in-degrees. Push every node with in-degree $0$ into a queue. Pop a node, add it to the order, and lower the in-degree of its out-neighbours, pushing those that reach $0$. If the order has fewer than $n$ nodes, there is a cycle. **Complexity:** $O(n + m)$.

```cpp
int n = 5;
vector<vector<int>> adj = {{}, {2, 3}, {4}, {4}, {5}, {}};
vector<int> indeg(n + 1, 0), order;
for (int u = 1; u <= n; u++)
    for (int v : adj[u]) indeg[v]++;
queue<int> q;
for (int u = 1; u <= n; u++)
    if (indeg[u] == 0) q.push(u);
while (!q.empty()) {
    int u = q.front();
    q.pop();
    order.push_back(u);
    for (int v : adj[u])
        if (--indeg[v] == 0) q.push(v);
}
for (int u : order) cout << u << ' ';   // 1 2 3 4 5
```

### Order from DFS
Run DFS and add a node to a list when its call **finishes**. A node finishes only after everything reachable from it, so the reversed list is a topological order. **Complexity:** $O(n + m)$.

```cpp
int n = 5;
vector<vector<int>> adj = {{}, {2, 3}, {4}, {4}, {5}, {}};
vector<bool> vis(n + 1, false);
vector<int> order;
function<void(int)> dfs = [&](int u) {
    vis[u] = true;
    for (int v : adj[u])
        if (!vis[v]) dfs(v);
    order.push_back(u);   // u finishes
};
for (int u = 1; u <= n; u++)
    if (!vis[u]) dfs(u);
reverse(order.begin(), order.end());
for (int u : order) cout << u << ' ';   // 1 3 2 4 5
```

### DP in topological order
Process nodes in the order; when $u$ is processed, every edge into $u$ has already been used, so `dp[u]` is final and can be pushed along its edges. **Complexity:** $O(n + m)$.

## Example: Course Schedule
**Problem.** There are $n$ courses and $m$ requirements "course $a$ before course $b$". Print an order that takes every course, or IMPOSSIBLE.

**Idea.** The requirements are edges $a \to b$; any topological order is an answer. Kahn's algorithm finds one, and if it outputs fewer than $n$ courses, the requirements contain a cycle.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        indeg[b]++;
    }
    queue<int> q;
    for (int u = 1; u <= n; u++)
        if (indeg[u] == 0) q.push(u);
    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() < n) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (int u : order) cout << u << ' ';
    cout << '\n';
}
```

## Example: Game Routes
**Problem.** A game has $n$ levels joined by $m$ one-way teleporters, with no cycles. Count the routes from level $1$ to level $n$, modulo $10^9 + 7$.

**Idea.** `dp[u]` = the number of routes from $1$ to $u$, with `dp[1] = 1`. In topological order, add `dp[u]` to `dp[v]` for every edge $u \to v$. Kahn's algorithm gives the order; start it from **all** nodes with in-degree $0$, not only node $1$, or some in-degrees never reach $0$.

```graph
node 1@0,1 2@1,0 3@1,2 4@2,1
edge 1>2 1>3 2>4 3>4 1>4
cap $dp = [1, 1, 1, 3]$: node $4$ is reached by $1 \to 4$, $1 \to 2 \to 4$ and $1 \to 3 \to 4$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        indeg[b]++;
    }
    vector<long long> dp(n + 1, 0);
    dp[1] = 1;
    queue<int> q;
    for (int u = 1; u <= n; u++)
        if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            dp[v] = (dp[v] + dp[u]) % MOD;
            if (--indeg[v] == 0) q.push(v);
        }
    }
    cout << dp[n] << '\n';
}
```

## Common mistakes
- Running a topological sort on a graph with a cycle and not checking that all $n$ nodes came out.
- Starting Kahn's algorithm only from node $1$: other sources must be pushed too.
- Forgetting to reverse the DFS finishing order.
- Counting paths without the modulo.

## Problems
- [Course Schedule](https://cses.fi/problemset/task/1679) Easy
- [Longest Path](https://atcoder.jp/contests/dp/tasks/dp_g) Easy
- [Game Routes](https://cses.fi/problemset/task/1681) Medium
- [Longest Flight Route](https://cses.fi/problemset/task/1680) Medium
- [Fox And Names](https://codeforces.com/problemset/problem/510/C) Medium
