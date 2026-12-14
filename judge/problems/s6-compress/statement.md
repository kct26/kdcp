---
title: Smallest Ranks
session: 6
order: 2
lesson: map-multimap
---

Replace each of $n$ integers $a_1, \ldots, a_n$ by a positive integer $b_i$ so that the order is kept exactly: $a_i < a_j$ gives $b_i < b_j$, equal values get equal numbers, and $a_i > a_j$ gives $b_i > b_j$. Among all such choices, make the largest $b_i$ as small as possible, and print $b$.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print $b_1, \ldots, b_n$ on one line.

## Constraints

- $1 \le T \le 20$
- $1 \le n \le 2 \cdot 10^5$
- $-10^{12} \le a_i \le 10^{12}$

## Sample

```input
2
5
30 -4 30 7 -4
3
1000000000000 -1000000000000 0
```

```output
3 1 3 2 1
3 1 2
```

The answer is each value's rank among the distinct values: sort, remove duplicates, then find each value's position with `lower_bound` (or store the ranks in a `map`).
