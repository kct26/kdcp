---
title: XOR Equals k
session: 8
order: 1
lesson: bit-manipulation
---

You are given $n$ non-negative integers $a_1, \ldots, a_n$ and a number $k$. Count the segments $[l, r]$ ($1 \le l \le r \le n$) with $a_l \oplus a_{l+1} \oplus \cdots \oplus a_r = k$, where $\oplus$ is bitwise XOR.

## Input

The first line holds $T$. Each test case has a line with $n$ and $k$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the number of segments.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$, and the sum of $n$ over all test cases is at most $2 \cdot 10^5$
- $0 \le a_i, k < 2^{30}$

## Sample

```input
2
5 3
1 2 0 3 1
3 0
6 6 6
```

```output
4
2
```

In the first case the segments are [1, 2], [1, 3], [3, 4] and [4, 4].

XOR works like a sum here: with prefix XORs $p_0 = 0$ and $p_i = p_{i-1} \oplus a_i$, the segment $[l, r]$ has XOR $p_r \oplus p_{l-1}$. So it equals $k$ exactly when $p_{l-1} = p_r \oplus k$. Walk left to right, keep a `map` from prefix value to how many times it has appeared, and add the count of $p_r \oplus k$ at each step. The answer can reach about $2 \cdot 10^{10}$, so use `long long`.
