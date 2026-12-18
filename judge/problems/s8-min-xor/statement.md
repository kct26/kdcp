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
