---
title: Coverage
session: 9
order: 3
lesson: two-pointers
---

There are $n$ villages on a number line. Village $i$ stands at coordinate $x_i$ and has $a_i$ people. Find the smallest length $r - l$ of a closed segment $[l, r]$ such that the villages inside it have at least $S$ people in total. If no segment works, print $-1$.

## Input

The first line holds $T$. Each test case starts with a line holding $n$ and $S$, then $n$ lines, the $i$-th containing $x_i$ and $a_i$.

## Output

For each test case print the smallest length, or $-1$.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$
- $0 \le x_i \le 10^9$ (several villages may share a coordinate)
- $1 \le a_i \le 10^9$
- $1 \le S \le 10^{15}$

## Sample

```input
1
5 8
1 2
2 3
5 4
7 1
8 3
```

```output
3
```

The segment $[5, 8]$ holds $4 + 1 + 3 = 8$ people.
