---
title: XOR Basis (Linear Basis)
summary: Gaussian elimination over bits for questions about XORs of subsets.
---

Which values can you get as the XOR of some subset of a list? Thinking of each number as a vector of bits, XOR is vector addition, and the reachable values form a **linear space**. An **XOR basis** keeps at most one number per highest bit (at most $\log C$ numbers) that can make exactly the same values as the whole list. It answers "can I make $x$?", "what is the largest XOR?" and "how many subsets give $x$?".

## How it works

The basis has a slot for every bit $b$, holding a number whose highest set bit is $b$ (or $0$ if empty). To insert $x$, go from the top bit down: when $x$ has bit $b$ set, XOR it with the number in slot $b$ to clear that bit; if the slot is empty, $x$ goes there. If $x$ becomes $0$, it was already reachable.

```array
bit: 3 2 1 0
basis[3]: 1 0 0 1
basis[2]: 0 1 0 0
basis[1]: 0 0 1 0
6: 0 0 0 0
dim 4:0 4:1 4:2 4:3
cap Inserting $2, 4, 6, 9$: $6 = 110$ becomes $010$ after XOR with $4$, then $0$ after XOR with $2$, so it adds nothing. The basis has $3$ numbers.
```

## Operations

### `insert(x)`
Reduce $x$ from the highest bit down; store it in the first empty slot it reaches. Returns whether $x$ was new (independent). **Complexity:** $O(\log C)$.

### `canMake(x)`
Reduce $x$ the same way without storing it: $x$ is reachable exactly when it becomes $0$. **Complexity:** $O(\log C)$.

### `maxXor()`
Start from $0$ and go from the top bit down, taking the XOR with slot $b$ whenever it makes the result bigger. **Complexity:** $O(\log C)$.

```cpp
vector<long long> basis(4, 0);
int rank = 0;
auto insert = [&](long long x) {
    for (int b = 3; b >= 0; b--) {
        if (!(x >> b & 1)) continue;
        if (!basis[b]) { basis[b] = x; rank++; return true; }
        x ^= basis[b];
    }
    return false;   // x was already reachable
};
auto canMake = [&](long long x) {
    for (int b = 3; b >= 0; b--)
        if ((x >> b & 1) && basis[b]) x ^= basis[b];
    return x == 0;
};
for (long long x : {2, 4, 6, 9}) insert(x);
long long best = 0;
for (int b = 3; b >= 0; b--) best = max(best, best ^ basis[b]);
cout << rank << ' ' << best << ' ' << canMake(6) << canMake(1) << '\n';   // 3 15 10
```

### `countSubsets(x)`
If $n$ numbers give a basis of size $r$, every reachable value is made by exactly $2^{n - r}$ subsets (the $n - r$ dependent numbers can be chosen freely, and the basis fixes the rest). **Complexity:** $O(1)$ with powers of two.

## Example: (Zero XOR Subset)-less
**Problem.** Split an array of $n \le 2 \cdot 10^5$ numbers into the most consecutive segments such that no non-empty group of segments has XOR $0$. Print $-1$ if impossible.

**Idea.** Segment XORs are differences of prefix XORs $s_i$. The XOR of a group of segments is an XOR of some of the cut prefix values $s_{i_1}, \ldots, s_{i_k}$, where the last one $s_n$ is always used. So the chosen prefix values must be linearly independent, and the most we can choose is the rank of all prefix XORs. If $s_n = 0$, every split fails: $-1$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> basis(31, 0);
    int rank = 0, prefix = 0;
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        prefix ^= a;
        int x = prefix;
        for (int b = 30; b >= 0 && x; b--) {
            if (!(x >> b & 1)) continue;
            if (!basis[b]) { basis[b] = x; rank++; break; }
            x ^= basis[b];
        }
    }
    printf("%d\n", prefix == 0 ? -1 : rank);
}
```

## Example: Mahmoud and Ehab and yet another xor task
**Problem.** An array of $n \le 10^5$ numbers below $2^{20}$ and $q$ queries $(l, x)$: how many subsets of the first $l$ elements have XOR $x$? Answer modulo $10^9 + 7$.

**Idea.** Answer the queries offline, sorted by $l$, while inserting the elements one by one. With rank $r$ after $l$ elements, the answer is $2^{l - r}$ if $x$ can be made, otherwise $0$. $O((n + q) \cdot 20)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> a(n);
    for (int& v : a) scanf("%d", &v);
    vector<array<int, 3>> queries(q);   // l, x, index
    for (int i = 0; i < q; i++) scanf("%d %d", &queries[i][0], &queries[i][1]), queries[i][2] = i;
    sort(queries.begin(), queries.end());
    vector<long long> pow2(n + 1, 1), answer(q);
    for (int i = 1; i <= n; i++) pow2[i] = pow2[i - 1] * 2 % MOD;
    vector<int> basis(20, 0);
    int rank = 0, added = 0;
    for (auto [l, x, idx] : queries) {
        while (added < l) {   // insert a[added]
            int v = a[added++];
            for (int b = 19; b >= 0 && v; b--) {
                if (!(v >> b & 1)) continue;
                if (!basis[b]) { basis[b] = v; rank++; break; }
                v ^= basis[b];
            }
        }
        for (int b = 19; b >= 0; b--)
            if ((x >> b & 1) && basis[b]) x ^= basis[b];
        answer[idx] = (x == 0) ? pow2[l - rank] : 0;
    }
    for (long long v : answer) printf("%lld\n", v);
}
```

## Common mistakes
- Reducing only by the slot of the current highest bit and forgetting to continue to lower bits.
- Too few slots: numbers below $2^{30}$ need bits $29$ to $0$, and $64$-bit values need `long long` and `1LL << b`.
- Forgetting that the empty subset (XOR $0$) is included when counting subsets.
- Mixing up the number of elements $n$ with the rank $r$ in $2^{n - r}$.

## Problems
- [(Zero XOR Subset)-less](https://codeforces.com/problemset/problem/1101/G) Medium
- [Mahmoud and Ehab and yet another xor task](https://codeforces.com/problemset/problem/959/F) Hard
- [Maximum Xor Subarray](https://cses.fi/problemset/task/1655) Easy
