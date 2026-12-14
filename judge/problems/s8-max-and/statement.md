---
title: Largest AND of k
session: 8
order: 3
lesson: bit-manipulation
---

You are given $n$ non-negative integers $a_1, \ldots, a_n$ and a number $k$. Choose exactly $k$ different positions. What is the largest possible bitwise AND of the chosen elements?

## Input

The first line holds $T$. Each test case has a line with $n$ and $k$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the largest AND.

## Constraints

- $1 \le T \le 24$
- $1 \le k \le n \le 2 \cdot 10^5$, and the sum of $n$ over all test cases is at most $2 \cdot 10^5$
- $0 \le a_i < 2^{30}$

## Sample

```input
2
5 2
3 5 6 12 7
3 3
1 2 4
```

```output
6
0
```

In the first case 6 AND 7 = 6. No pair has an AND of 7 or more.

Decide the answer bit by bit, from bit 29 down to 0: a higher bit is worth more than all lower bits together. Keep `ans`, the bits fixed so far, and try `cand = ans | (1 << b)`. It is possible if at least $k$ elements contain every bit of `cand`, that is `(x & cand) == cand`. That is 30 passes over the array.
