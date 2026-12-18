---
title: Nearest Multiple to the Right
session: 10
order: 2
lesson: sieve
---

You are given $n$ integers $a_1, \ldots, a_n$. For every position $i$, find the smallest position $j$ with $i < j \le n$ such that $a_j$ is divisible by $a_i$. If there is no such $j$, the answer for $i$ is $-1$.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the $n$ answers on one line.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 10^5$
- $1 \le a_i \le 10^5$

## Sample

```input
2
7
2 3 4 6 2 12 5
1
1
```

```output
3 4 6 6 6 -1 -1
-1
```
