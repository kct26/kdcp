---
title: DP with Bitset
summary: Speed up a true/false DP about 64 times by updating 64 states with one machine operation.
---

Many DPs only store true or false: "can this sum be reached?", "can node $u$ reach node $v$?". Storing these flags in a `bitset` packs $64$ of them into one machine word, and operations like OR and shift handle all $64$ at once. An $O(nW)$ DP becomes $O\left(\dfrac{nW}{64}\right)$, often the difference between too slow and fast.

## How it works

For subset sums, `can[s]` says whether sum $s$ is reachable. Adding an item of size $c$ makes every reachable $s$ also give $s + c$. As a bitset this is one line: `can |= can << c`, a shift of the whole array by $c$ places and an OR.

```array
index 0
before: 1 0 1 0 1 0 1 0 0 0
shifted: 0 0 0 1 0 1 0 1 0 1
after: 1 0 1 1 1 1 1 1 0 1
hl 2:3 2:5 2:7 2:9
cap Sums $\{0, 2, 4, 6\}$ and a new coin $3$: shifting by $3$ gives $\{3, 5, 7, 9\}$, and the OR keeps both.
```

## Steps

### Choose a size
A `bitset<N>` needs $N$ known when compiling: use the largest possible value plus one. **Complexity:** each whole-bitset operation costs $\dfrac{N}{64}$ word operations.

### Subset sums
Start with only bit $0$ set and do `can |= can << c` for every item. **Complexity:** $O\left(\dfrac{nW}{64}\right)$.

```cpp
bitset<16> can;
can[0] = 1;
for (int c : {4, 2, 5, 2}) can |= can << c;
for (int s = 1; s < 16; s++)
    if (can[s]) cout << s << ' ';   // 2 4 5 6 7 8 9 11 13
```

### Reachability
In a DAG, the set of nodes reachable from $u$ is $u$ itself plus the union of the sets of its out-neighbours. With bitsets, a union is an OR. Process nodes in reverse topological order. **Complexity:** $O\left(\dfrac{n(n + m)}{64}\right)$.

## Example: Money Sums
**Problem.** $n \le 100$ coins with values up to $1000$. List every sum you can make with some of the coins (at least one).

**Idea.** The total is at most $10^5$, so a `bitset<100001>` of reachable sums and one shift-OR per coin. Print every set bit except $0$. About $100 \cdot \dfrac{10^5}{64} \approx 1.6 \cdot 10^5$ word operations.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    bitset<100001> can;
    can[0] = 1;
    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;
        can |= can << c;
    }
    cout << can.count() - 1 << '\n';
    for (int s = 1; s <= 100000; s++)
        if (can[s]) cout << s << ' ';
    cout << '\n';
}
```

## Example: Reachable Nodes
**Problem.** A DAG with $n \le 5 \cdot 10^4$ nodes and $m \le 10^5$ edges. For every node, count the nodes reachable from it (itself included).

**Idea.** `reach[u]` is a bitset with bit $u$ set, OR-ed with `reach[v]` for every edge $u \to v$. Process nodes in reverse topological order (from Kahn's algorithm), so every `reach[v]` is final when it is used. The answer is `reach[u].count()`. Memory: $n$ bitsets of $n$ bits, about $300$ MB at the limit, which this problem allows.

```graph
node 1@0,1 2@1,0 3@2,0 4@1,2 5@3,1
edge 1>2 1>3 1>4 2>3 3>5 4>5
cap Reachable counts: $5, 3, 2, 2, 1$. For example $\mathit{reach}[2] = \{2\} \cup \mathit{reach}[3] = \{2, 3, 5\}$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 50001;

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
    vector<int> order;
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
    vector<bitset<N>> reach(n + 1);
    for (int i = n - 1; i >= 0; i--) {   // reverse topological order
        int u = order[i];
        reach[u][u] = 1;
        for (int v : adj[u]) reach[u] |= reach[v];
    }
    for (int u = 1; u <= n; u++) cout << reach[u].count() << ' ';
    cout << '\n';
}
```

## Common mistakes
- A bitset that is too small: `can << c` silently drops bits shifted past the end.
- Declaring a huge `bitset` as a local variable: it lives on the stack and can overflow it; make it global or put it in a `vector`.
- Looping over bits one by one (`for s … if (can[s])`) inside the DP, which removes the speed-up.
- Forgetting that `count()` includes bit $0$ (the empty choice).

## Problems
- [Money Sums](https://cses.fi/problemset/task/1745) Easy
- [Reachable Nodes](https://cses.fi/problemset/task/2138) Medium
- [Reachability Queries](https://cses.fi/problemset/task/2143) Hard
- [Alex and a TV Show](https://codeforces.com/problemset/problem/1097/F) Hard
