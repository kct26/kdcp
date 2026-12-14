---
title: Full Window
session: 9
order: 5
lesson: two-pointers
---

You are given a list $a$ of $n$ numbers, each between $1$ and $m$, and a list $b$ of $m$ positive integers. Find the length of the shortest contiguous segment of $a$ in which every value $i$ (from $1$ to $m$) appears at least $b_i$ times. If there is none, print $-1$.

## Input

The first line holds $T$. Each test case has a line with $n$ and $m$, a line with $a_1, \ldots, a_n$, and a line with $b_1, \ldots, b_m$.

## Output

For each test case print the shortest length, or $-1$.

## Constraints

- $1 \le T \le 24$
- $1 \le m \le n \le 2 \cdot 10^5$
- $1 \le a_i \le m$
- $1 \le b_i \le n$

## Sample

```input
1
5 3
1 2 1 3 2
2 1 1
```

```output
4
```

The segment `1 2 1 3` has value $1$ twice and the values $2$ and $3$ once.

Use two pointers with a count of each value in the window and a counter `good` of how many values already reach their quota. Move the right end forward; when the count of $a_r$ becomes exactly $b_{a_r}$, `good` goes up by one. While `good` equals $m$, the window is valid: record its length, then remove $a_l$ from the left (if its count was exactly at the quota, `good` goes down) and move $l$ forward. Each pointer moves at most $n$ times, so this is $O(n + m)$.
