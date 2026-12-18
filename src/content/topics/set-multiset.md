---
title: Set & Multiset
summary: Keep values sorted while inserting and erasing, with O(log n) search for the nearest value.
---

A `set` keeps distinct values in sorted order; a `multiset` also keeps repeated values. Like `map`, both are **red-black trees**, so inserting, erasing and searching take $O(\log n)$. Use them when you need the smallest value at least $x$, the largest value below $x$, or the neighbours of a value, while the data keeps changing.

## How it works

The values are kept in a balanced binary search tree: smaller values to the left, bigger to the right. Walking down from the root finds a value, or the place where it would go, in $O(\log n)$ steps. Iterating goes through the values in increasing order.

```tree
(20 (10 (5) (15)) (30 (25) (40)))
hl 20 30 25 20-30 30-25
cap `lower_bound(22)` walks $20 \to 30 \to 25$ and returns $25$, the smallest value $\ge 22$.
```

## Operations

### `s.insert(x)`
Adds `x`. A `set` ignores `x` if it is already there; a `multiset` adds another copy. **Complexity:** $O(\log n)$.

```cpp
set<int> s;
multiset<int> ms;
for (int x : {5, 1, 5, 3}) {
    s.insert(x);
    ms.insert(x);
}
cout << s.size() << ' ' << ms.size() << '\n';   // 3 4
for (int x : s) cout << x << ' ';               // 1 3 5
```

### `s.count(x)` / `s.find(x)`
`count` returns how many copies of `x` there are. `find` returns an iterator to `x`, or `s.end()` if it is missing. **Complexity:** $O(\log n)$ (`count` on a multiset also adds the number of copies).

```cpp
set<int> s = {1, 3, 5};
cout << s.count(3) << ' ' << s.count(4) << '\n';   // 1 0
cout << (s.find(4) == s.end()) << '\n';            // 1
```

### `s.erase(x)` / `s.erase(it)`
`erase(x)` removes **every** copy of `x`. `erase(it)` removes only the element the iterator points to. **Complexity:** $O(\log n)$.

```cpp
multiset<int> ms = {2, 2, 2, 7};
ms.erase(ms.find(2));          // removes one 2
cout << ms.count(2) << '\n';   // 2
ms.erase(2);                   // removes all the 2s
cout << ms.size() << '\n';     // 1
```

### `s.lower_bound(x)` / `s.upper_bound(x)`
`lower_bound(x)` points to the smallest element $\ge x$; `upper_bound(x)` points to the smallest element $> x$. Both return `s.end()` if there is none. **Complexity:** $O(\log n)$.

```cpp
set<int> s = {5, 10, 15, 20, 25, 30, 40};
cout << *s.lower_bound(22) << ' '    // 25
     << *s.lower_bound(25) << ' '    // 25
     << *s.upper_bound(25) << '\n';  // 30
```

### `prev(it)` / `next(it)`
Move an iterator to the previous or next element. The largest element $< x$ is `prev(s.lower_bound(x))`, and the largest element $\le x$ is `prev(s.upper_bound(x))`, in both cases only if the iterator is not `s.begin()`. **Complexity:** $O(1)$ on average.

```cpp
set<int> s = {5, 10, 15, 20};
auto it = s.lower_bound(12);                 // 15
if (it != s.begin()) cout << *prev(it) << ' ';   // 10: the largest value below 12
auto jt = s.upper_bound(15);                 // 20
if (jt != s.begin()) cout << *prev(jt) << '\n';   // 15: the largest value at most 15
```

### `*s.begin()` / `*s.rbegin()`
The smallest and the largest element. The set must not be empty. **Complexity:** $O(1)$.

```cpp
multiset<int> ms = {8, 3, 9, 3};
cout << *ms.begin() << ' ' << *ms.rbegin() << '\n';   // 3 9
ms.erase(prev(ms.end()));                            // remove one copy of the largest
cout << *ms.rbegin() << '\n';                        // 8
```

## Example: Concert Tickets
**Problem.** There are $n$ tickets with prices $h_i$. Customers arrive one by one; customer $j$ will pay at most $t_j$ and buys the most expensive ticket that costs at most $t_j$. Print the price each customer pays, or $-1$.

**Idea.** Keep the prices in a `multiset` (prices can repeat). The ticket we want is the largest price $\le t_j$: take `upper_bound(t)`, the first price $> t_j$, and step one back. If `upper_bound` is already `begin()`, every ticket is too expensive. Erase the ticket with `erase(it)` so only one copy is removed. Each customer costs $O(\log n)$.

```array
prices: 3 5 5 7 8
hl 2
ptr 3 upper_bound(6)
cap A customer with $t = 6$: `upper_bound(6)` points to $7$; one step back is $5$, the most expensive ticket they can afford.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    multiset<int> tickets;
    for (int i = 0; i < n; i++) {
        int h;
        cin >> h;
        tickets.insert(h);
    }
    while (m--) {
        int t;
        cin >> t;
        auto it = tickets.upper_bound(t);
        if (it == tickets.begin()) {
            cout << -1 << '\n';
            continue;
        }
        --it;                   // the largest price <= t
        cout << *it << '\n';
        tickets.erase(it);      // remove only this ticket
    }
}
```

## Example: Towers
**Problem.** Cubes arrive one by one with sizes $k_1, \ldots, k_n$. A cube can be put on top of a tower whose top cube is **strictly larger**, or start a new tower. Build as few towers as possible.

**Idea.** Keep the top cube of every tower in a `multiset`. For a new cube $k$, put it on the tower with the **smallest top that is still larger than $k$**: `upper_bound(k)`. Choosing the smallest such top keeps the big tops free for big cubes later. If there is none, start a new tower. The answer is the size of the multiset; the total is $O(n \log n)$.

```array
k: 3 8 2 1 5
hl 0 2 3
hl2 1 4
cap Tops after each cube: $\{3\}$, $\{3, 8\}$, $\{2, 8\}$, $\{1, 8\}$, $\{1, 5\}$. Two towers: $3, 2, 1$ and $8, 5$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    multiset<int> tops;
    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;
        auto it = tops.upper_bound(k);
        if (it != tops.end()) tops.erase(it);   // put the cube on that tower
        tops.insert(k);
    }
    cout << tops.size() << '\n';
}
```

## Common mistakes
- `ms.erase(x)` on a multiset removes all copies. Use `ms.erase(ms.find(x))` to remove one.
- Dereferencing `s.end()`, or calling `prev` on `s.begin()`: check first.
- Writing `lower_bound(s.begin(), s.end(), x)`: on a set this is $O(n)$. Use `s.lower_bound(x)`.
- Using a `set` when values can repeat: the copies disappear.

## Problems
- [Minimum Loss](https://www.hackerrank.com/challenges/minimum-loss/problem) Easy
- [Movie Festival II](https://cses.fi/problemset/task/1632) Medium
- [Traffic Lights](https://cses.fi/problemset/task/1163) Medium
- [Median](https://oj.vnoi.info/problem/icpc22_mb_h) Hard
- [Concert Tickets](https://cses.fi/problemset/task/1091) Easy
- [Towers](https://cses.fi/problemset/task/1073) Medium
- [Sliding Window Median](https://cses.fi/problemset/task/1076) Medium
- [Coffee Break](https://codeforces.com/problemset/problem/1041/C) Medium
