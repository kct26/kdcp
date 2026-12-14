---
title: Sum of Segment ANDs
session: 8
order: 5
lesson: bit-manipulation
---

You are given $n$ non-negative integers $a_1, \ldots, a_n$. For every segment $[l, r]$ ($1 \le l \le r \le n$) take the bitwise AND $a_l \mathbin{\&} a_{l+1} \mathbin{\&} \cdots \mathbin{\&} a_r$. Print the sum of these values over all segments.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the sum.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 10^5$, and the sum of $n$ over all test cases is at most $3 \cdot 10^5$
- $0 \le a_i < 2^{30}$

## Sample

```input
2
3
3 1 2
4
6 6 6 6
```

```output
7
60
```

In the first case the segments give 3, 1, 2, 3 AND 1 = 1, 1 AND 2 = 0 and 0, which add up to 7. In the second case all 10 segments have AND 6.

Count each bit on its own. Bit $b$ is set in a segment's AND exactly when every element of the segment has bit $b$. Walking left to right, keep `run`, the number of consecutive elements ending here that have bit $b$. Exactly `run` segments end here with bit $b$ set, so add $\mathit{run} \cdot 2^b$ to the answer. The sum can reach about $5 \cdot 10^{18}$, which still fits in `long long`.
