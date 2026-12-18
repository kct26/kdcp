---
title: Erasing a Permutation
session: 9
order: 4
lesson: two-pointers
---

You are given a permutation $a$ of the numbers $1$ to $n$. While the list is not empty, do this operation:

- Find the positions $i$ and $j$ of the smallest and the largest element of the current list.
- Erase every element from position $\min(i, j)$ to position $\max(i, j)$, both ends included. The remaining elements keep their order.

When one element is left, the operation erases it. How many operations are done until the list is empty?

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the number of operations.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$
- $a$ is a permutation of $1, \ldots, n$

## Sample

```input
4
1
1
3
2 1 3
4
3 1 4 2
5
1 2 3 4 5
```

```output
1
2
2
1
```

In the third case the first operation erases `1 4`, leaving `3 2`; the second erases both.
