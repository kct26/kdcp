---
title: Sum of Pair ORs
session: 8
order: 7
lesson: bit-manipulation
---

You are given $n$ non-negative integers $a_1, \ldots, a_n$. For every pair of positions $i < j$ take the bitwise OR $a_i \mathbin{|} a_j$. Print the sum of these values over all pairs.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the sum.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 10^5$
- $0 \le a_i < 2^{30}$

## Sample

```input
2
4
1 2 4 7
3
3 5 6
```

```output
35
21
```

In the first case the six pairs give $1 \mathbin{|} 2 = 3$, $1 \mathbin{|} 4 = 5$, $2 \mathbin{|} 4 = 6$ and $7$ for the three pairs with $7$: $3 + 5 + 6 + 21 = 35$. In the second case every pair gives $7$.

Count each bit on its own. Bit $b$ is set in $a_i \mathbin{|} a_j$ unless **both** numbers miss it. If $z$ numbers miss bit $b$, then $\frac{z(z-1)}{2}$ of the $\frac{n(n-1)}{2}$ pairs miss it, and every other pair adds $2^b$. The sum can reach about $5.4 \cdot 10^{18}$, which still fits in `long long`.
