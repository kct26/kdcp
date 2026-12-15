---
title: DSU & DSU Rollback
summary: Merge sets and check whether two elements are in the same set, in almost constant time, and undo merges.
---

A **disjoint set union** (DSU, also called union-find) keeps elements split into groups and supports two operations: merge two groups, and check whether two elements are in the same group. Use it for connectivity while edges are added, Kruskal's minimum spanning tree, and grouping problems.

## How it works

Every group is stored as a tree, and the **root** of the tree is the name of the group. Each element only stores its parent `p[x]`; a root is its own parent. To find the group of $x$, follow parents up to the root. To merge two groups, hang one root under the other.

```tree
(1 (2) (3 (4)) (5))
hl 4 3 1 1-3 3-4
cap The group $\{1, 2, 3, 4, 5\}$ with root $1$. `find(4)` walks $4 \to 3 \to 1$.
```

Two tricks keep the trees flat. **Union by size**: hang the smaller tree under the bigger one, so depth stays $O(\log n)$. **Path compression**: after `find(x)`, point every node on the way directly at the root. Together each operation costs almost $O(1)$.

## Operations

### `find(x)`
Returns the root of the group of $x$, and compresses the path on the way back. **Complexity:** almost $O(1)$ amortized.

```cpp
vector<int> p = {0, 1, 1, 2, 3};   // 4 -> 3 -> 2 -> 1, and 1 is a root
function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
cout << find(4) << '\n';                // 1
cout << p[4] << ' ' << p[3] << '\n';    // 1 1: both now point straight at the root
```

### `unite(a, b)`
Finds both roots; if they differ, hangs the smaller tree under the bigger one and adds the sizes. Returns whether a merge happened. **Complexity:** almost $O(1)$ amortized.

```cpp
int n = 5;
vector<int> p(n), sz(n, 1);
iota(p.begin(), p.end(), 0);
function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
auto unite = [&](int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    return true;
};
unite(0, 1); unite(2, 3); unite(1, 3);
cout << (find(0) == find(3)) << ' ' << sz[find(2)] << ' ' << unite(0, 2) << '\n';   // 1 4 0
```

### `find(a) == find(b)`
Two elements are in the same group exactly when they have the same root. `sz[find(x)]` is the size of the group of $x$. **Complexity:** almost $O(1)$.

### `rollback()`
To undo merges, drop path compression (it changes many parents) and keep union by size, so depth stays $O(\log n)$. Push each merge on a stack; `rollback()` pops the last one and restores the two values it changed. **Complexity:** $O(\log n)$ per `find`, $O(1)$ per rollback.

```cpp
int n = 4;
vector<int> p(n), sz(n, 1);
iota(p.begin(), p.end(), 0);
vector<pair<int, int>> history;   // (child root, parent root)
auto find = [&](int x) { while (p[x] != x) x = p[x]; return x; };
auto unite = [&](int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    history.push_back({b, a});
};
auto rollback = [&]() {
    auto [b, a] = history.back();
    history.pop_back();
    p[b] = b;
    sz[a] -= sz[b];
};
unite(0, 1); unite(1, 2);
cout << (find(0) == find(2));
rollback();   // undo the merge with 2
cout << (find(0) == find(2)) << (find(0) == find(1)) << '\n';   // 101
```

## Example: Road Construction
**Problem.** There are $n$ cities and no roads. $m$ roads are built one by one. After each road, print the number of connected components and the size of the largest one.

**Idea.** Start with $n$ components of size $1$. Each road that joins two different groups lowers the count by $1$, and the new size is a candidate for the largest. Sizes only grow, so keep a running maximum. $O(m)$ almost.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<int> p, sz;

int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int main() {
    int n, m;
    cin >> n >> m;
    p.resize(n + 1);
    sz.assign(n + 1, 1);
    iota(p.begin(), p.end(), 0);
    int components = n, largest = 1;
    while (m--) {
        int a, b;
        cin >> a >> b;
        a = find(a), b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b);
            p[b] = a;
            sz[a] += sz[b];
            components--;
            largest = max(largest, sz[a]);
        }
        cout << components << ' ' << largest << '\n';
    }
}
```

## Example: Road Reparation
**Problem.** $n$ cities and $m$ roads with repair costs. Repair roads so that all cities are connected, as cheaply as possible, or print IMPOSSIBLE.

**Idea.** This is a **minimum spanning tree**. Kruskal's algorithm: sort roads by cost and take a road whenever its ends are in different groups (a DSU check), otherwise it would close a cycle. The cheapest road between two groups is always safe to take. If fewer than $n - 1$ roads are taken, the graph is not connected. $O(m \log m)$.

```graph
node 1@0,0 2@2,0 3@1,1 4@2,2
edge 1-2:3 2-3:1 1-3:2 3-4:4 2-4:5
hl 2-3 1-3 3-4
cap Kruskal takes $2\text{-}3$ (cost $1$) and $1\text{-}3$ (cost $2$), skips $1\text{-}2$ (both ends already joined), takes $3\text{-}4$ (cost $4$). Total $7$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<int> p;

int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }

int main() {
    int n, m;
    cin >> n >> m;
    vector<array<long long, 3>> roads(m);   // (cost, a, b)
    for (auto& [c, a, b] : roads) cin >> a >> b >> c;
    sort(roads.begin(), roads.end());
    p.resize(n + 1);
    iota(p.begin(), p.end(), 0);
    long long total = 0;
    int taken = 0;
    for (auto [c, a, b] : roads) {
        int ra = find(a), rb = find(b);
        if (ra == rb) continue;   // would close a cycle
        p[ra] = rb;
        total += c;
        taken++;
    }
    if (taken < n - 1) cout << "IMPOSSIBLE\n";
    else cout << total << '\n';
}
```

## Common mistakes
- Merging `a` and `b` themselves instead of their roots: `p[b] = a` without calling `find` first.
- Updating `sz` of a node that is not a root; only the root's size is meaningful.
- Using path compression together with rollback: the undo no longer restores the old trees.
- Deep recursion in `find` before any compression; union by size keeps the depth at $O(\log n)$.

## Problems
- [Road Construction](https://cses.fi/problemset/task/1676) Easy
- [Road Reparation](https://cses.fi/problemset/task/1675) Easy
- [Union-Find](https://open.kattis.com/problems/unionfind) Easy
- [Roads not only in Berland](https://codeforces.com/problemset/problem/25/D) Medium
- [Bipartite Checking](https://codeforces.com/problemset/problem/813/F) Hard
