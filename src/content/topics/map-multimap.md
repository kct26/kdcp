---
title: Map & Multimap
summary: Store key → value pairs sorted by key, with O(log n) insert, search and erase.
---

A `map` stores pairs `<key, value>`: each key has exactly one value. Inside it is a **red-black tree** (a balanced binary search tree), so the pairs are always kept sorted by key and every operation takes $O(\log n)$.

## How it works

Every pair you add is compared with the others **by its key only**. The tree keeps them in increasing order of key, so you can search for a key, or for the first key that is at least some value, in $O(\log n)$.

```tree
(Khoi (Binh (An) (Duc)) (Long () (Minh)))
hl Khoi Binh Duc Khoi-Binh Binh-Duc
cap Searching for `Duc`: at each node go left if the key is smaller, right if it is bigger. The tree has height about $\log_2 n$.
```

To use it, include the header and declare the types of the key and the value:

```cpp
#include <map>
#include <string>
using namespace std;

map<string, int> age;   // key: a name, value: an age

int main() {}
```

## Operations

### `m[key]`
Returns the value stored for `key`. If `key` is missing, it first adds `key` with the value `0` (or the empty value of the type). **Complexity:** $O(\log n)$.

```cpp
map<string, int> m;
m["Khoi"] = 30;
m["Long"] = 24;
m["An"] = 10;
cout << m["Long"] << '\n';   // 24
cout << m["Binh"] << '\n';   // 0, and "Binh" is now in the map
```

### `m.find(key)`
Returns an iterator to the pair with this key, or `m.end()` if the key is not there. It never adds anything. **Complexity:** $O(\log n)$.

```cpp
map<string, int> m = {{"Khoi", 30}, {"Long", 24}, {"An", 10}};
auto it = m.find("Long");
if (it != m.end())
    cout << it->first << ' ' << it->second << '\n';   // Long 24
else
    cout << "not found\n";
```

### `m.count(key)`
Returns `1` if the key is in the map and `0` if not. Use it to test a key without adding it. **Complexity:** $O(\log n)$.

```cpp
map<string, int> m = {{"An", 10}};
cout << m.count("An") << ' ' << m.count("Binh") << '\n';   // 1 0
```

### `m.lower_bound(key)`
Returns an iterator to the first pair whose key is **at least** `key`, or `m.end()` if there is none. **Complexity:** $O(\log n)$.

```cpp
map<int, string> m = {{10, "An"}, {24, "Long"}, {30, "Khoi"}};
auto it = m.lower_bound(24);
cout << it->first << ' ' << it->second << '\n';   // 24 Long
it = m.lower_bound(25);
cout << it->first << ' ' << it->second << '\n';   // 30 Khoi
```

### `m.upper_bound(key)`
Returns an iterator to the first pair whose key is **greater than** `key`, or `m.end()` if there is none. **Complexity:** $O(\log n)$.

```cpp
map<int, string> m = {{10, "An"}, {24, "Long"}, {30, "Khoi"}};
auto it = m.upper_bound(24);
cout << it->first << '\n';                      // 30
cout << (m.upper_bound(30) == m.end()) << '\n'; // 1: no key is greater than 30
```

### `m.erase(key)` / `m.erase(it)`
Removes the pair with this key, or the pair the iterator points to. **Complexity:** $O(\log n)$.

```cpp
map<string, int> m = {{"Khoi", 30}, {"Long", 24}, {"An", 10}};
m.erase("Long");
m.erase(m.begin());          // removes "An", the smallest key
cout << m.size() << '\n';    // 1
```

### `for (auto& [key, value] : m)`
A range-for visits the pairs in increasing order of key. **Complexity:** $O(n)$.

```cpp
map<string, int> m = {{"Khoi", 30}, {"Long", 24}, {"An", 10}};
for (auto& [name, a] : m) cout << name << ' ' << a << '\n';
// An 10
// Khoi 30
// Long 24
```

### `size()`, `empty()`, `clear()`, `swap()`
`size()` returns the number of pairs, `empty()` returns whether there are none, `clear()` removes everything, and `a.swap(b)` exchanges two maps. **Complexity:** $O(1)$ for all, except `clear()`, which is $O(n)$.

```cpp
map<string, int> a = {{"An", 10}}, b;
a.swap(b);
cout << a.empty() << ' ' << b.size() << '\n';   // 1 1
b.clear();
```

### `multimap` and `unordered_map`
A `multimap` is a map that allows several pairs with the same key; it has no `[]`, so add pairs with `insert({key, value})`. An `unordered_map` is used like a map but is a **hash table**: operations take $O(1)$ on average, but the keys are not sorted and there is no `lower_bound`.

```cpp
multimap<string, int> score;
score.insert({"An", 7});
score.insert({"An", 9});
cout << score.count("An") << '\n';   // 2

unordered_map<int, int> freq;
freq[5]++;
freq[5]++;
cout << freq[5] << '\n';             // 2
```

## Example: Registration System
**Problem.** Users register one after another. If a name has not been used, the system answers `OK` and saves it. Otherwise it answers with the name followed by the smallest number that makes it new: the second `abc` gets `abc1`, the third `abc2`, and so on.

```input
5
nguoi_tinh_mua_dong
co_be_xi_xon
co_be_xi_xon
co_be_xi_xon
nguoi_tinh_mua_dong
```

```output
OK
OK
co_be_xi_xon1
co_be_xi_xon2
nguoi_tinh_mua_dong1
```

**Idea.** Keep `cnt[name]`, the number of people who have registered with `name` so far, in a `map<string, int>`. For a new request:

- if `cnt.find(name) == cnt.end()`, the name is new: print `OK` and set `cnt[name] = 1`;
- otherwise print `name` followed by `cnt[name]`, then increase `cnt[name]`.

Each request costs $O(\log n)$, so $n$ requests cost $O(n \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, int> cnt;   // name -> how many people registered with it
    while (n--) {
        string name;
        cin >> name;
        if (cnt.find(name) == cnt.end()) {
            cout << "OK\n";
            cnt[name] = 1;
        } else {
            cout << name << cnt[name] << '\n';
            cnt[name]++;
        }
    }
}
```

## Example: Sum of Two Values
**Problem.** Given $n \le 2 \cdot 10^5$ positive integers $a_1, \ldots, a_n$ and a target $M$, find two positions $i < j$ with $a_i + a_j = M$, or print `IMPOSSIBLE`.

**Idea.** Go through the array from left to right. At position $j$ we need an earlier $i$ with $a_i = M - a_j$. Store `pos[x]`, the position where the value $x$ was seen, in a `map<int, int>`:

1. if `pos.find(M - a[j]) != pos.end()`, print `pos[M - a[j]]` and $j$, and stop;
2. otherwise save `pos[a[j]] = j` and move on.

For $M = 6$ and $a = [3, 2, 5, 4, 5]$: we save `pos[3] = 1`, `pos[2] = 2`, `pos[5] = 3`, and at $j = 4$ we find `pos[2]`, so the answer is $2, 4$.

```array
index 1
a: 3 2 5 4 5
hl 1 3
ptr 3 j
cap At $j = 4$ we need $6 - 4 = 2$, and `pos[2] = 2` is already in the map.
```

Why not a plain array `pos[]`? The values go up to $10^9$, so the array would need $10^9$ cells, about 4 GB of memory. A map only stores the values that actually appear.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long M;
    cin >> n >> M;
    map<long long, int> pos;   // value -> position where it was seen
    for (int j = 1; j <= n; j++) {
        long long a;
        cin >> a;
        auto it = pos.find(M - a);
        if (it != pos.end()) {
            cout << it->second << ' ' << j << '\n';
            return 0;
        }
        pos[a] = j;
    }
    cout << "IMPOSSIBLE\n";
}
```

## Common mistakes
- Writing `if (m[key] > 0)` to test a key: `m[key]` adds the key when it is missing. Use `find` or `count`.
- Using `unordered_map` on Codeforces: special tests can make it very slow. Use `map`, or a custom hash.
- Changing a map while looping over it with a range-for. To erase while looping, use `it = m.erase(it)`.
- Forgetting that `multimap` has no `[]`.

## Problems
- [Registration System](https://codeforces.com/problemset/problem/4/C) Easy
- [Sum of Two Values](https://cses.fi/problemset/task/1640) Easy
- [Good Subarrays](https://codeforces.com/problemset/problem/1398/C) Medium
- [Reorder Cards](https://atcoder.jp/contests/abc213/tasks/abc213_c) Easy
- [Bathroom Stalls](https://dmoj.ca/problem/gcj17qrc) Medium
- [Playlist](https://cses.fi/problemset/task/1141) Easy
- [Subarray Sums II](https://cses.fi/problemset/task/1661) Medium
- [Subarray Divisibility](https://cses.fi/problemset/task/1662) Medium
