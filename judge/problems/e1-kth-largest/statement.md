---
title: K-th Largest So Far
session: 7
exam: 1
order: 4
lesson: heap
---

You are given a list $a$ of $n$ integers and a positive integer $k$. For every $i$ from $k$ to $n$, find the $k$-th largest element among $a_1, a_2, \ldots, a_i$. Equal values count separately.

## Input

The first line holds $T$. Each test case has a line with $n$ and $k$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print $n - k + 1$ integers on one line: the answers for the prefixes of length $k, k + 1, \ldots, n$.

## Constraints

- $1 \le T \le 24$
- $1 \le k \le n \le 2 \cdot 10^5$
- $-10^9 \le a_i \le 10^9$

## Sample

```input
3
7 3
4 1 6 8 2 10 5
5 2
7 7 2 9 9
4 1
-5 -8 -2 -3
```

```output
1 4 4 6 6
7 7 7 9
-5 -5 -2 -2
```

Keep the $k$ largest values seen so far in a **min-heap**. Push each new value; if the heap now has $k + 1$ values, pop the smallest, which can never be among the $k$ largest again. Once the heap has $k$ values, its top is the $k$-th largest. Each step costs $O(\log k)$.
