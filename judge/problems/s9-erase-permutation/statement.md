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

Simulating with a `vector` costs $O(n)$ per operation, which is too slow when each operation erases only two elements. Instead keep two pointers on the **values**: `lo`, the smallest value still present, and `hi`, the largest. Keep the original positions of the elements still present in a `set`. One operation erases the positions from the smaller to the larger of `pos[lo]` and `pos[hi]`: walk through that range of the set and erase each position, marking its value as gone. Then move `lo` up and `hi` down past values that are gone. Every element is erased once, so the total is $O(n \log n)$.
