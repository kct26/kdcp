---
title: Persistent Data Structures
summary: Keep every old version of a segment tree by copying only the nodes an update changes.
---

A **persistent** data structure keeps all its past versions: after an update, both the old and the new version can still be queried. For a segment tree this is cheap. An update changes only the $O(\log n)$ nodes on one root-to-leaf path, so copy just those and share everything else with the old version.

## How it works

An update never changes a node. It creates a **new** node for each node on the path, whose children point to the new node below on the path and to the **old** child on the other side. The new root is the new version; the old root still describes the old version.

```graph
node R1@1,0 R2@3,0 A@0,1 B@2,1 B2@3,1 C@1.5,2 D@2.5,2 D2@3.5,2
edge R1>A R1>B B>C B>D R2>A R2>B2 B2>C B2>D2
hl R2 B2 D2 R2>A R2>B2 B2>C B2>D2
cap Version $2$ (green) changed one leaf: it created new copies of the root, of $B$ and of the leaf $D$. It reuses $A$ and $C$ from version $1$, which is unchanged.
```

Each update adds about $\log_2 n$ nodes, so $q$ updates use $O(n + q \log n)$ memory. Store nodes in big arrays (`L`, `R`, `sum`) instead of using pointers.

## Operations

### `update(prev, pos, v)`
Returns the root of a new version that is `prev` with $v$ added at `pos`. Copy the node, recurse into the side containing `pos`, keep the other child. **Complexity:** $O(\log n)$ time and new nodes.

### `query(root, l, r)`
An ordinary segment tree query, started at the root of the wanted version. **Complexity:** $O(\log n)$.

```cpp
int n = 4;
vector<int> L(1, 0), R(1, 0);
vector<long long> sum(1, 0);   // node 0 is an empty tree: all zeros, children point to itself
function<int(int, int, int, int, long long)> update = [&](int prev, int l, int r, int pos, long long v) {
    int cur = L.size();
    L.push_back(L[prev]); R.push_back(R[prev]); sum.push_back(sum[prev] + v);
    if (r - l > 1) {
        int m = (l + r) / 2;
        if (pos < m) { int c = update(L[prev], l, m, pos, v); L[cur] = c; }
        else { int c = update(R[prev], m, r, pos, v); R[cur] = c; }
    }
    return cur;
};
function<long long(int, int, int, int, int)> query = [&](int x, int l, int r, int a, int b) -> long long {
    if (x == 0 || b <= l || r <= a) return 0;
    if (a <= l && r <= b) return sum[x];
    int m = (l + r) / 2;
    return query(L[x], l, m, a, b) + query(R[x], m, r, a, b);
};
vector<int> root = {0};
root.push_back(update(root.back(), 0, n, 1, 5));   // version 1: a[1] += 5
root.push_back(update(root.back(), 0, n, 3, 2));   // version 2: a[3] += 2
cout << query(root[1], 0, n, 0, 4) << ' ' << query(root[2], 0, n, 0, 4) << '\n';   // 5 7
```

### `kth(u, v, k)`
Build version $i$ by inserting $a_1, \ldots, a_i$ as counts over the sorted values. Version $r$ minus version $l - 1$ holds the counts of $a_l, \ldots, a_r$. Walk down both trees together: if the left child of the difference holds more than $k$ values, the answer is on the left, otherwise subtract and go right. **Complexity:** $O(\log n)$.

## Example: Range Queries and Copies
**Problem.** Start with one array of $n$ numbers. Queries: set position $a$ of array $k$ to $x$; print the sum of $[a, b]$ in array $k$; make a copy of array $k$ that becomes a new array.

**Idea.** Each array is just a root. A copy pushes the same root again ($O(1)$). Setting a value is adding the difference from the old value, which creates a new root that replaces array $k$'s root. Sums are normal queries. Build the first array with $n$ updates.

```cpp
#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> L(1, 0), R(1, 0);
vector<long long> sum(1, 0);

int update(int prev, int l, int r, int pos, long long v) {
    int cur = L.size();
    L.push_back(L[prev]);
    R.push_back(R[prev]);
    sum.push_back(sum[prev] + v);
    if (r - l > 1) {
        int m = (l + r) / 2;
        if (pos < m) { int c = update(L[prev], l, m, pos, v); L[cur] = c; }
        else { int c = update(R[prev], m, r, pos, v); R[cur] = c; }
    }
    return cur;
}

long long query(int x, int l, int r, int a, int b) {
    if (x == 0 || b <= l || r <= a) return 0;
    if (a <= l && r <= b) return sum[x];
    int m = (l + r) / 2;
    return query(L[x], l, m, a, b) + query(R[x], m, r, a, b);
}

int main() {
    int q;
    cin >> n >> q;
    L.reserve(1 << 23), R.reserve(1 << 23), sum.reserve(1 << 23);
    int root = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        root = update(root, 0, n, i, x);
    }
    vector<int> roots = {root};
    while (q--) {
        int type, k;
        cin >> type >> k;
        k--;
        if (type == 1) {
            int a;
            long long x;
            cin >> a >> x;
            a--;
            long long old = query(roots[k], 0, n, a, a + 1);
            roots[k] = update(roots[k], 0, n, a, x - old);
        } else if (type == 2) {
            int a, b;
            cin >> a >> b;
            cout << query(roots[k], 0, n, a - 1, b) << '\n';
        } else {
            roots.push_back(roots[k]);
        }
    }
}
```

## Example: K-th Smallest in a Range
**Problem.** An array of $n$ numbers and $q$ queries $(l, r, k)$: print the $k$-th smallest number among $a_l, \ldots, a_r$.

**Idea.** Compress the values to $0, \ldots, m - 1$. Version $i$ is a count tree of $a_1, \ldots, a_i$. For a query, walk down versions $r$ and $l - 1$ together: the left child holds `sum[L[v]] - sum[L[u]]` values of the range; go left if $k$ is at most that, otherwise subtract it and go right. The leaf is the answer. $O((n + q) \log n)$.

```array
index 1
a: 1 5 2 6 3 7 4
range 1 4 l..r = 2..5
cap The query $(2, 5, 3)$: the values $5, 2, 6, 3$ sorted are $2, 3, 5, 6$, so the answer is $5$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<int> L(1, 0), R(1, 0), cnt(1, 0);

int insert(int prev, int l, int r, int pos) {
    int cur = L.size();
    L.push_back(L[prev]);
    R.push_back(R[prev]);
    cnt.push_back(cnt[prev] + 1);
    if (r - l > 1) {
        int m = (l + r) / 2;
        if (pos < m) { int c = insert(L[prev], l, m, pos); L[cur] = c; }
        else { int c = insert(R[prev], m, r, pos); R[cur] = c; }
    }
    return cur;
}

int kth(int u, int v, int l, int r, int k) {   // k-th smallest (from 1) in version v minus version u
    if (r - l == 1) return l;
    int m = (l + r) / 2, left = cnt[L[v]] - cnt[L[u]];
    if (k <= left) return kth(L[u], L[v], l, m, k);
    return kth(R[u], R[v], m, r, k - left);
}

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = vals.size();
    vector<int> root(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int pos = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
        root[i + 1] = insert(root[i], 0, m, pos);
    }
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << vals[kth(root[l - 1], root[r], 0, m, k)] << '\n';
    }
}
```

## Common mistakes
- Changing a node in place instead of copying it: older versions silently change too.
- Too little memory: allocate about $n + q \cdot (\log_2 n + 2)$ nodes, or reserve vectors.
- Writing `L[cur] = update(...)` with vectors: `update` can resize the vector and make `L[cur]` point to freed memory. Store the result in a variable first.
- Subtracting the wrong pair of versions: the range $[l, r]$ is version $r$ minus version $l - 1$.

## Problems
- [Range Queries and Copies](https://cses.fi/problemset/task/1737) Medium
- [Army Creation](https://codeforces.com/problemset/problem/813/E) Hard
- [Distinct Values Queries](https://cses.fi/problemset/task/1734) Medium
