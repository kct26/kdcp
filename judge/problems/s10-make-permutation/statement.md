---
title: Make a Permutation
session: 10
order: 3
lesson: sieve
---

You are given $n$ positive integers $a_1, \ldots, a_n$. A list of $n$ numbers is a **permutation** if every integer from $1$ to $n$ appears in it exactly once, in any order. For example $[3, 1, 4, 2]$ is a permutation, but $[1, 2, 2, 4]$ and $[1, 2, 3, 5]$ are not.

Before you start, choose one integer $k \ge 2$; it stays the same for the whole process. In one operation, pick a position $i$ where $a_i$ is divisible by $k$ and replace $a_i$ with $\dfrac{a_i}{k}$.

What is the smallest number of operations that turns $a$ into a permutation? If it cannot be done, print $-1$.

For example, for $a = [1, 4, 6, 8]$ choose $k = 2$: replace $6$ with $3$, $8$ with $4$, and one $4$ with $2$. The result $[1, 4, 3, 2]$ is a permutation, after $3$ operations.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the smallest number of operations, or $-1$.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$
- $1 \le a_i \le 2 \cdot 10^5$

## Sample

```input
4
4
1 4 6 8
4
3 1 4 2
3
1 1 3
1
8
```

```output
3
0
-1
1
```
