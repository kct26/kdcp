---
title: Merge Two Lists
session: 9
order: 2
lesson: two-pointers
---

You are given two lists $a$ and $b$ with $n$ and $m$ integers, each already sorted in non-decreasing order. Merge them into one list $c$ of $n + m$ integers, also in non-decreasing order. Keep every element, including equal ones.

## Input

The first line holds $T$. Each test case has a line with $n$ and $m$, a line with $a_1, \ldots, a_n$ and a line with $b_1, \ldots, b_m$.

## Output

For each test case print the $n + m$ integers of $c$ on one line.

## Constraints

- $1 \le T \le 24$
- $1 \le n, m$ and $n + m \le 2 \cdot 10^5$
- $-10^9 \le a_i, b_i \le 10^9$
- $a_1 \le a_2 \le \cdots \le a_n$ and $b_1 \le b_2 \le \cdots \le b_m$

## Sample

```input
2
4 5
1 3 5 7
2 3 4 6 8
3 4
-5 -2 0
-3 -2 0 2
```

```output
1 2 3 3 4 5 6 7 8
-5 -3 -2 -2 0 0 2
```

Keep one pointer $i$ in $a$ and one pointer $j$ in $b$. The next element of $c$ is the smaller of $a_i$ and $b_j$; write it and move that pointer forward. When one list runs out, copy the rest of the other one. Each element is written once, so this takes $O(n + m)$, with no sorting needed.
