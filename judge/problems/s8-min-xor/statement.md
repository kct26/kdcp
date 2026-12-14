---
title: Smallest Pair XOR
session: 8
order: 4
lesson: bit-manipulation
---

You are given $n$ non-negative integers $a_1, \ldots, a_n$. Find the smallest value of $a_i \oplus a_j$ over all pairs $1 \le i < j \le n$, where $\oplus$ is bitwise XOR.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the smallest XOR.

## Constraints

- $1 \le T \le 24$
- $2 \le n \le 2 \cdot 10^5$, and the sum of $n$ over all test cases is at most $2 \cdot 10^5$
- $0 \le a_i < 2^{30}$

## Sample

```input
2
4
8 3 10 5
3
7 7 1
```

```output
2
0
```

In the first case $8 \oplus 10 = 2$.

Sort the array. The best pair is always two neighbours in sorted order: if $x \le y \le z$, then $x \oplus z$ is never smaller than both $x \oplus y$ and $y \oplus z$, because the highest bit where $x$ and $z$ differ is also where one of the other pairs differs. So the answer is the minimum of $a_i \oplus a_{i+1}$ after sorting. Taking the pair with the smallest difference is not enough: $7$ and $8$ differ by $1$, but $7 \oplus 8 = 15$.
