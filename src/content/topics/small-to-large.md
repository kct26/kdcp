---
title: Merge Small to Large
summary: Always merge the smaller set into the larger one; every element moves only O(log n) times.
---

Many tree problems ask something about the set of values in each subtree: how many distinct colours, which colour is most frequent. Building every subtree's set from scratch is $O(n^2)$. **Small to large** builds a node's set from its children's sets, always pouring the **smaller** set into the larger one, which brings the total down to $O(n \log n)$ moves.

## How it works

When an element moves from a smaller set into a larger one, the set it ends up in is at least twice as big as the one it came from. A set can double only $\log_2 n$ times before it holds all $n$ elements, so each element moves at most $\log_2 n$ times. With `std::set` or `std::map`, each move costs another $O(\log n)$.

```tree
("1: {2, 3, 1}" ("2: {3}") ("3: {2, 1}" ("4: {2}") ("5: {1}")))
hl "3: {2, 1}"
cap Colours $2, 3, 2, 2, 1$ on nodes $1$ to $5$. Each node's set is its own colour joined with its children's sets. At node $1$ the bigger set (from node $3$) is kept and the smaller set $\{3\}$ is poured into it.
```

## Steps

### One set per node
Give each node a set containing its own value. Process nodes so that children come before parents (DFS finishing order, or BFS order reversed).

### Merge the smaller into the larger
To merge child $c$ into node $v$: if `S[v]` is smaller, `swap(S[v], S[c])` first (an $O(1)$ swap of the contents), then insert every element of `S[c]` into `S[v]`. **Complexity:** $O(n \log^2 n)$ in total with `set`.

```cpp
vector<set<int>> S = {{1, 2, 3, 4}, {3, 9}};
int v = 1, c = 0;                         // merge set c into set v
if (S[v].size() < S[c].size()) swap(S[v], S[c]);
for (int x : S[c]) S[v].insert(x);        // only the smaller set is walked
S[c].clear();
cout << S[v].size() << '\n';              // 5: {1, 2, 3, 4, 9}
```

### Answer while the set is complete
Right after all children are merged, the node's set holds exactly its subtree, so record the answer for the node then. Later merges move the set up to the parent.

## Example: Distinct Colors
**Problem.** A tree of $n \le 2 \cdot 10^5$ nodes, rooted at $1$, where every node has a colour. For each node, print the number of distinct colours in its subtree.

**Idea.** A `set<int>` per node, merged small to large from the leaves up; the answer for a node is the size of its set after its children are merged. Process nodes in reverse BFS order, so there is no deep recursion.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<set<int>> S(n + 1);
    for (int v = 1; v <= n; v++) {
        int c;
        cin >> c;
        S[v].insert(c);
    }
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> order = {1}, parent(n + 1, 0);
    for (int i = 0; i < (int)order.size(); i++) {   // BFS from the root
        int u = order[i];
        for (int w : adj[u])
            if (w != parent[u]) parent[w] = u, order.push_back(w);
    }
    vector<int> answer(n + 1);
    for (int i = n - 1; i >= 0; i--) {   // children before parents
        int v = order[i];
        answer[v] = S[v].size();         // all children are merged into S[v] already
        int p = parent[v];
        if (p == 0) continue;
        if (S[p].size() < S[v].size()) swap(S[p], S[v]);
        for (int x : S[v]) S[p].insert(x);
        S[v].clear();
    }
    for (int v = 1; v <= n; v++) cout << answer[v] << ' ';
    cout << '\n';
}
```

## Example: Lomsat gelral
**Problem.** A tree rooted at $1$ with a colour on each node. A colour **dominates** a subtree if no other colour appears more often there. For every node, print the sum of all dominating colours of its subtree.

**Idea.** Keep for each node a `map<colour, count>`, plus the highest count `best` and the sum `total` of colours with that count. When a colour's count rises above `best`, it becomes the only dominating colour; when it equals `best`, add it to `total`. Merging small to large only adds counts, so these two values can be updated during the merge. Swap the extra values together with the maps.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<map<int, int>> cnt(n + 1);
    vector<int> best(n + 1, 1);
    vector<long long> total(n + 1);
    for (int v = 1; v <= n; v++) {
        int c;
        cin >> c;
        cnt[v][c] = 1;
        total[v] = c;
    }
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> order = {1}, parent(n + 1, 0);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int w : adj[u])
            if (w != parent[u]) parent[w] = u, order.push_back(w);
    }
    vector<long long> answer(n + 1);
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        answer[v] = total[v];
        int p = parent[v];
        if (p == 0) continue;
        if (cnt[p].size() < cnt[v].size()) {   // keep the bigger map at p
            swap(cnt[p], cnt[v]);
            swap(best[p], best[v]);
            swap(total[p], total[v]);
        }
        for (auto [c, k] : cnt[v]) {
            int now = cnt[p][c] += k;
            if (now > best[p]) best[p] = now, total[p] = c;
            else if (now == best[p]) total[p] += c;
        }
        cnt[v].clear();
    }
    for (int v = 1; v <= n; v++) cout << answer[v] << ' ';
    cout << '\n';
}
```

## Common mistakes
- Always merging the child into the parent without comparing sizes: a long path makes it $O(n^2)$.
- Copying a set instead of swapping it: `S[p] = S[v]` copies every element; `swap` is $O(1)$.
- Reading a node's answer after its set was already merged into the parent.
- Forgetting to swap the extra values (like `best` and `total`) together with the map.

## Problems
- [Distinct Colors](https://cses.fi/problemset/task/1139) Medium
- [Lomsat gelral](https://codeforces.com/problemset/problem/600/E) Medium
- [Tree Requests](https://codeforces.com/problemset/problem/570/D) Hard
