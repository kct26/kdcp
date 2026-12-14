---
title: One Seat Each
session: 4
order: 5
lesson: heap
---

There are $n$ guests and seats numbered $1, 2, 3, \ldots$ Guest $i$ accepts only a seat numbered from $1$ to $r_i$, and seating them brings value $w_i$. Each seat holds at most one guest, and you may leave guests unseated.

Find the maximum total value of seated guests.

## Input

The first line holds $T$. Each test case has a line with $n$, a line with $r_1, \ldots, r_n$, and a line with $w_1, \ldots, w_n$.

## Output

For each test case print the maximum total value.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 2 \cdot 10^5$, and the sum of $n$ over all test cases is at most $7 \cdot 10^5$
- $1 \le r_i, w_i \le 10^9$

## Sample

```input
2
5
1 1 2 3 3
4 6 5 2 1
3
1000000000 2 1
7 7 7
```

```output
13
21
```

In the first case seat 1 takes the guest worth 6, seat 2 the guest worth 5, and seat 3 the guest worth 2.

This is the deadline problem in disguise: sort by $r_i$, keep the seated values in a min-heap, and drop the smallest whenever more guests are seated than $r_i$ allows.
