---
title: SOS DP (Sum over Subsets)
summary: For every mask, add up a value over all of its submasks in O(n · 2ⁿ).
---

**SOS DP** (sum over subsets) computes, for every mask $m$ of $n$ bits, the sum of $f(s)$ over all submasks $s$ of $m$. Looping over submasks directly costs $O(3^n)$; SOS DP does it in $O(n \cdot 2^n)$, about $2 \cdot 10^7$ steps for $n = 20$. Use it for questions like "how many numbers in the list are submasks of $x$?" for every $x$.

## How it works

Handle the bits one at a time. After processing bits $0, \ldots, i$, `F[m]` holds the sum over submasks of $m$ that may differ from $m$ only in those bits. To add bit $i$: for every mask that has bit $i$, add the value of the same mask without bit $i$.

```array
mask: 000 001 010 011 100 101 110 111
f: 1 2 3 4 5 6 7 8
F: 1 3 4 10 6 14 16 36
hl 2:5
hl2 1:0 1:1 1:4 1:5
cap $F[101] = f[000] + f[001] + f[100] + f[101] = 1 + 2 + 5 + 6 = 14$: the sum over all submasks (red).
```

## Steps

### Submask sums
For each bit $i$, then for each mask with bit $i$ set: `F[mask] += F[mask ^ (1 << i)]`. The loop over bits must be the **outer** loop. **Complexity:** $O(n \cdot 2^n)$.

```cpp
int n = 3;
vector<long long> F = {1, 2, 3, 4, 5, 6, 7, 8};   // f, then summed in place
for (int i = 0; i < n; i++)
    for (int mask = 0; mask < (1 << n); mask++)
        if (mask >> i & 1) F[mask] += F[mask ^ (1 << i)];
for (long long x : F) cout << x << ' ';   // 1 3 4 10 6 14 16 36
```

### Superset sums
To sum over all masks that **contain** $m$, add in the other direction: for masks **without** bit $i$, `G[mask] += G[mask | (1 << i)]`. **Complexity:** $O(n \cdot 2^n)$.

### Other operations
The same loops work with any operation that combines values: maximum, minimum, or "any element found so far". Only the line inside the loop changes.

## Example: Bit Problem
**Problem.** Given $n$ numbers $x_1, \ldots, x_n$ below $2^{20}$, for each $x$ count the $y$ in the list with: $x \mathbin{|} y = x$; $x \mathbin{\&} y = x$; $x \mathbin{\&} y \ne 0$.

**Idea.** $x \mathbin{|} y = x$ means $y$ is a submask of $x$: submask sums of the counts. $x \mathbin{\&} y = x$ means $y$ is a supermask of $x$: superset sums. $x \mathbin{\&} y = 0$ means $y$ is a submask of the complement of $x$, so the third answer is $n$ minus the submask sum at the complement.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int B = 20, FULL = (1 << B) - 1;
    int n;
    scanf("%d", &n);
    vector<int> x(n), sub(1 << B, 0), sup(1 << B, 0);
    for (int& v : x) {
        scanf("%d", &v);
        sub[v]++, sup[v]++;
    }
    for (int i = 0; i < B; i++)
        for (int mask = 0; mask <= FULL; mask++) {
            if (mask >> i & 1) sub[mask] += sub[mask ^ (1 << i)];
            else sup[mask] += sup[mask | (1 << i)];
        }
    for (int v : x) printf("%d %d %d\n", sub[v], sup[v], n - sub[FULL ^ v]);
}
```

## Example: Compatible Numbers
**Problem.** For each $a_i$ in a list of $n \le 10^6$ numbers below $4 \cdot 10^6$, print any $a_j$ with $a_i \mathbin{\&} a_j = 0$, or $-1$.

**Idea.** $a_i \mathbin{\&} a_j = 0$ means $a_j$ is a submask of the complement of $a_i$. Let `any[mask]` be some list element that is a submask of `mask` ($-1$ if none). Start with `any[a] = a` for the list elements and spread it with the submask loops, keeping the value already found. The answer for $a_i$ is `any[FULL ^ a_i]`, with $22$ bits.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int B = 22, FULL = (1 << B) - 1;
    int n;
    scanf("%d", &n);
    vector<int> a(n), any(1 << B, -1);
    for (int& v : a) {
        scanf("%d", &v);
        any[v] = v;
    }
    for (int i = 0; i < B; i++)
        for (int mask = 0; mask <= FULL; mask++)
            if ((mask >> i & 1) && any[mask] == -1) any[mask] = any[mask ^ (1 << i)];
    for (int v : a) printf("%d ", any[FULL ^ v]);
    printf("\n");
}
```

## Common mistakes
- Putting the loop over masks outside the loop over bits: then submasks are counted several times.
- Using too few bits: the complement must be taken over all bits a number can have.
- Arrays of $2^{22}$ `long long` when `int` is enough: watch the memory limit.
- Forgetting fast input for $10^6$ numbers.

## Problems
- [Bit Problem](https://cses.fi/problemset/task/1654) Medium
- [Compatible Numbers](https://codeforces.com/problemset/problem/165/E) Medium
- [Jzzhu and Numbers](https://codeforces.com/problemset/problem/449/D) Hard
