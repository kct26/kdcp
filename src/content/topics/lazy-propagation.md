---
title: Segment Tree Techniques
summary: Range updates with lazy tags, and walking down the tree to find a position.
---

A plain segment tree changes one element at a time. **Lazy propagation** lets it add to (or set) a whole range in $O(\log n)$, by leaving a note on a node instead of updating everything below it. A second technique, **walking down the tree**, finds a position (the first element $\ge x$, the $k$-th one) in $O(\log n)$.

## How it works

When an update covers a node's whole segment, change the node's value and store a **tag** on it ("add $3$ to everything below"), and stop there. The children are updated only later, when some operation has to go into them: then the tag is **pushed** one level down. Every operation still visits $O(\log n)$ nodes.

```tree
("[0,8) 24" ("[0,4) 16 +2" ("[0,2) 4") ("[2,4) 4")) ("[4,8) 8" ("[4,6) 4") ("[6,8) 4")))
hl "[0,4) 16 +2"
cap All eight elements start at $2$. Adding $2$ to $[0, 4)$ changes only this node (sum $8 \to 16$, tag $+2$) and the root above it. Its children still show $4$ until an operation goes below and pushes the tag.
```

To use tags you must answer two questions: how a tag changes a node's value (add $v$ to a segment of length $\mathit{len}$: the sum grows by $v \cdot \mathit{len}$), and how two tags combine into one (two adds: add their sum).

## Steps

### Apply a tag to a node
Change the node's value as if the whole update had been done below, and merge the new tag into the node's stored tag. **Complexity:** $O(1)$.

### Push before going down
Before an operation visits the children of a node, apply the node's tag to both children and clear it. Then the children are correct. **Complexity:** $O(1)$.

### Range update and range query
Same recursion as a normal segment tree: stop at nodes fully inside the range (apply the tag there), skip nodes outside it, and otherwise push, recurse into both children, and recompute the node. **Complexity:** $O(\log n)$.

```cpp
struct Lazy {   // range add, range sum
    int n;
    vector<long long> t, tag;
    Lazy(int n) : n(n), t(4 * n, 0), tag(4 * n, 0) {}
    void apply(int x, int len, long long v) { t[x] += v * len; tag[x] += v; }
    void push(int x, int l, int r) {
        int m = (l + r) / 2;
        apply(2 * x, m - l, tag[x]);
        apply(2 * x + 1, r - m, tag[x]);
        tag[x] = 0;
    }
    void add(int a, int b, long long v, int x, int l, int r) {   // [a, b); node x covers [l, r)
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) { apply(x, r - l, v); return; }
        push(x, l, r);
        int m = (l + r) / 2;
        add(a, b, v, 2 * x, l, m);
        add(a, b, v, 2 * x + 1, m, r);
        t[x] = t[2 * x] + t[2 * x + 1];
    }
    long long sum(int a, int b, int x, int l, int r) {
        if (b <= l || r <= a) return 0;
        if (a <= l && r <= b) return t[x];
        push(x, l, r);
        int m = (l + r) / 2;
        return sum(a, b, 2 * x, l, m) + sum(a, b, 2 * x + 1, m, r);
    }
};
Lazy s(8);
s.add(0, 4, 2, 1, 0, 8);   // +2 on [0, 4)
s.add(2, 6, 1, 1, 0, 8);   // +1 on [2, 6)
cout << s.sum(0, 8, 1, 0, 8) << ' ' << s.sum(3, 5, 1, 0, 8) << '\n';   // 12 4
```

### Walk down the tree
To find the first position with value $\ge x$ in a max tree: if the root is $< x$ there is none; otherwise, at each node go left if the left child's maximum is $\ge x$, else right. One path from root to leaf. **Complexity:** $O(\log n)$, better than binary search plus queries, $O(\log^2 n)$.

## Example: Range Updates and Sums
**Problem.** An array of $n$ numbers and $q$ queries of three kinds: add $x$ to every element of $[a, b]$; set every element of $[a, b]$ to $x$; print the sum of $[a, b]$.

**Idea.** Lazy segment tree with two tags per node: a pending "set to $s$" and a pending "add $v$". Applying a **set** overwrites both (the sum becomes $s \cdot \mathit{len}$, the add is cleared). Applying an **add** keeps any pending set and increases the add. When pushing, give the children the set first, then the add; this is the order in which they happened.

```cpp
#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> t, setVal, addVal;
vector<bool> hasSet;

void applySet(int x, int len, long long s) {
    t[x] = s * len;
    hasSet[x] = true;
    setVal[x] = s;
    addVal[x] = 0;
}

void applyAdd(int x, int len, long long v) {
    t[x] += v * len;
    addVal[x] += v;
}

void push(int x, int l, int r) {
    int m = (l + r) / 2;
    if (hasSet[x]) {
        applySet(2 * x, m - l, setVal[x]);
        applySet(2 * x + 1, r - m, setVal[x]);
        hasSet[x] = false;
    }
    if (addVal[x] != 0) {
        applyAdd(2 * x, m - l, addVal[x]);
        applyAdd(2 * x + 1, r - m, addVal[x]);
        addVal[x] = 0;
    }
}

void update(int a, int b, int type, long long v, int x, int l, int r) {   // [a, b)
    if (b <= l || r <= a) return;
    if (a <= l && r <= b) {
        if (type == 1) applyAdd(x, r - l, v);
        else applySet(x, r - l, v);
        return;
    }
    push(x, l, r);
    int m = (l + r) / 2;
    update(a, b, type, v, 2 * x, l, m);
    update(a, b, type, v, 2 * x + 1, m, r);
    t[x] = t[2 * x] + t[2 * x + 1];
}

long long query(int a, int b, int x, int l, int r) {
    if (b <= l || r <= a) return 0;
    if (a <= l && r <= b) return t[x];
    push(x, l, r);
    int m = (l + r) / 2;
    return query(a, b, 2 * x, l, m) + query(a, b, 2 * x + 1, m, r);
}

int main() {
    int q;
    cin >> n >> q;
    t.assign(4 * n, 0);
    setVal.assign(4 * n, 0);
    addVal.assign(4 * n, 0);
    hasSet.assign(4 * n, false);
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        update(i, i + 1, 2, x, 1, 0, n);
    }
    while (q--) {
        int type, a, b;
        cin >> type >> a >> b;
        if (type == 3) cout << query(a - 1, b, 1, 0, n) << '\n';
        else {
            long long x;
            cin >> x;
            update(a - 1, b, type, x, 1, 0, n);
        }
    }
}
```

## Example: Hotel Queries
**Problem.** $n$ hotels in a row; hotel $i$ has $h_i$ free rooms. Groups arrive one by one; a group of size $r$ takes the **first** hotel with at least $r$ free rooms. Print the hotel for each group, or $0$.

**Idea.** A max segment tree over free rooms. Walk down from the root: go left whenever the left child's maximum is $\ge r$. At the leaf, subtract $r$ and update the path back up. With a power-of-two size, node `x` has children `2x` and `2x + 1`, and the walk is a simple loop. $O((n + m) \log n)$.

```array
index 1
rooms: 3 2 4 1 5 5 2 6
hl 2
cap A group of $4$: the first hotel with at least $4$ free rooms is hotel $3$. The walk goes left at the root ($\max(3, 2, 4, 1) = 4 \ge 4$), then right, then left.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    int size = 1;
    while (size < n) size *= 2;
    vector<int> t(2 * size, 0);   // padding hotels have 0 rooms
    for (int i = 0; i < n; i++) cin >> t[size + i];
    for (int i = size - 1; i >= 1; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    while (m--) {
        int r;
        cin >> r;
        if (t[1] < r) {
            cout << 0 << ' ';
            continue;
        }
        int x = 1;
        while (x < size) x = (t[2 * x] >= r) ? 2 * x : 2 * x + 1;   // go left if possible
        cout << x - size + 1 << ' ';
        t[x] -= r;
        for (x >>= 1; x >= 1; x >>= 1) t[x] = max(t[2 * x], t[2 * x + 1]);
    }
    cout << '\n';
}
```

## Common mistakes
- Forgetting to push before going into the children, so they miss earlier updates.
- Pushing the add tag before the set tag: a later "set" must wipe out an earlier "add", not the other way round.
- Multiplying the tag by the wrong length: a node covering $[l, r)$ has length $r - l$.
- Binary search plus range queries for "first position with value $\ge x$": correct but $O(\log^2 n)$; walking down is $O(\log n)$.

## Problems
- [Range Update Queries](https://cses.fi/problemset/task/1651) Easy
- [Range Updates and Sums](https://cses.fi/problemset/task/1735) Medium
- [Circular RMQ](https://codeforces.com/problemset/problem/52/C) Medium
- [Polynomial Queries](https://cses.fi/problemset/task/1736) Hard
- [XOR on Segment](https://codeforces.com/problemset/problem/242/E) Hard
- [Distinct Values Queries](https://cses.fi/problemset/task/1734) Medium
