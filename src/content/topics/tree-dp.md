---
title: DP on Trees
summary: Compute each node's answer from its children's answers; reroot to get the answer for every root.
---

In a rooted tree, the subtree of a node is made of the subtrees of its children. So a DP on trees computes `dp[v]` (an answer about the subtree of $v$) from the `dp` values of its children, from the leaves up to the root. **Rerooting** then turns the answer for one root into the answers for all $n$ possible roots in $O(n)$ more.

## How it works

Root the tree at node $1$ and process nodes so that every child comes before its parent. Each node often needs a few values, for example "the best answer if $v$ is chosen" and "if $v$ is not chosen".

```tree
(1 (2) (3 (4) (5)))
hl 2 4 5
cap A largest independent set (no two chosen nodes adjacent) is $\{2, 4, 5\}$. Node $3$ compares "take $3$" ($1 + $ its children not taken) with "skip $3$" (the best of each child).
```

## Steps

### Order the nodes
A BFS from the root gives an order where parents come before children; process it backwards to get children before parents. This avoids deep recursion on a path of $2 \cdot 10^5$ nodes. **Complexity:** $O(n)$.

```cpp
int n = 5;
vector<vector<int>> adj = {{}, {2, 3}, {1}, {1, 4, 5}, {3}, {3}};
vector<int> order = {1}, parent(n + 1, 0), size(n + 1, 1);
for (int i = 0; i < (int)order.size(); i++)
    for (int w : adj[order[i]])
        if (w != parent[order[i]]) parent[w] = order[i], order.push_back(w);
for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];   // children first
for (int v = 1; v <= n; v++) cout << size[v] << ' ';   // 5 1 3 1 1
```

### Combine the children
Write `dp[v]` in terms of the children: sums, products or maxima over the children. For independent sets: `take[v] = 1 + sum(skip[c])` and `skip[v] = sum(max(take[c], skip[c]))`. **Complexity:** $O(n)$.

### Reroot
To get an answer for every root, first compute everything for root $1$. Then move the root from a node $v$ to a child $c$: only the edge $v$–$c$ changes direction, so the answer for $c$ follows from the answer for $v$ in $O(1)$. Go from the root downwards (BFS order). **Complexity:** $O(n)$.

## Example: Independent Set
**Problem.** Paint each node of a tree with $n \le 10^5$ nodes white or black, so that no two black nodes are adjacent. Count the ways modulo $10^9 + 7$.

**Idea.** `white[v]` and `black[v]` = the number of ways for the subtree of $v$ with $v$ white or black. A white node allows anything below: multiply `white[c] + black[c]`. A black node needs white children: multiply `white[c]`. The answer is `white[1] + black[1]`.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> order = {1}, parent(n + 1, 0);
    for (int i = 0; i < (int)order.size(); i++)
        for (int w : adj[order[i]])
            if (w != parent[order[i]]) parent[w] = order[i], order.push_back(w);
    vector<long long> white(n + 1, 1), black(n + 1, 1);
    for (int i = n - 1; i > 0; i--) {   // every node except the root, children first
        int c = order[i], p = parent[c];
        white[p] = white[p] * ((white[c] + black[c]) % MOD) % MOD;
        black[p] = black[p] * white[c] % MOD;
    }
    cout << (white[1] + black[1]) % MOD << '\n';
}
```

## Example: Tree Distances II
**Problem.** For every node of a tree with $n \le 2 \cdot 10^5$ nodes, print the sum of its distances to all other nodes.

**Idea.** First, for root $1$: `size[v]` and `down[v]` = the sum of distances from $v$ to the nodes of its subtree, with `down[v] = sum(down[c] + size[c])`. So `answer[1] = down[1]`. Moving the root from $v$ to a child $c$ brings the `size[c]` nodes of $c$'s subtree one step closer and the other $n - \text{size}[c]$ nodes one step farther:
`answer[c] = answer[v] - size[c] + (n - size[c])`.

```array
index 1
node: 1 2 3 4 5
size: 5 1 3 1 1
answer: 6 9 5 8 8
hl 2:2
cap For the tree $1\text{-}2$, $1\text{-}3$, $3\text{-}4$, $3\text{-}5$: $\mathit{answer}[3] = 6 - 3 + (5 - 3) = 5$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> order = {1}, parent(n + 1, 0);
    for (int i = 0; i < (int)order.size(); i++)
        for (int w : adj[order[i]])
            if (w != parent[order[i]]) parent[w] = order[i], order.push_back(w);
    vector<long long> size(n + 1, 1), down(n + 1, 0), answer(n + 1, 0);
    for (int i = n - 1; i > 0; i--) {   // children first
        int c = order[i], p = parent[c];
        size[p] += size[c];
        down[p] += down[c] + size[c];
    }
    answer[1] = down[1];
    for (int i = 1; i < n; i++) {       // parents first: move the root down
        int c = order[i], p = parent[c];
        answer[c] = answer[p] - size[c] + (n - size[c]);
    }
    for (int v = 1; v <= n; v++) cout << answer[v] << ' ';
    cout << '\n';
}
```

## Common mistakes
- Recursive DFS on a path of $2 \cdot 10^5$ nodes overflowing the stack on some judges; use a BFS order.
- Going back to the parent as if it were a child: always skip `parent[v]`.
- In rerooting, using the values for the old root without removing the child's own contribution.
- Distances summed in `int`: the total can reach about $2 \cdot 10^{10}$.

## Problems
- [Independent Set](https://atcoder.jp/contests/dp/tasks/dp_p) Easy
- [Tree Matching](https://cses.fi/problemset/task/1130) Easy
- [Tree Distances I](https://cses.fi/problemset/task/1132) Medium
- [Tree Distances II](https://cses.fi/problemset/task/1133) Medium
- [Tree with Maximum Cost](https://codeforces.com/problemset/problem/1092/F) Medium
- [Subtree](https://atcoder.jp/contests/dp/tasks/dp_v) Hard
