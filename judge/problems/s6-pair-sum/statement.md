---
title: Pairs That Add Up
session: 6
order: 1
lesson: map-multimap
---

Given $n$ integers $a_1, \ldots, a_n$ and a target $M$, count the index pairs $(i, j)$ with $i < j$ and $a_i + a_j = M$.

## Input

The first line holds $T$. Each test case has a line with $n$ and $M$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the number of pairs.

## Constraints

- $1 \le T \le 20$
- $1 \le n \le 2 \cdot 10^5$
- $-10^{12} \le a_i \le 10^{12}, -2 \cdot 10^{12} \le M \le 2 \cdot 10^{12}$

## Sample

```input
2
5 6
1 5 3 3 5
4 0
2 -2 -2 0
```

```output
3
2
```

In the first case the pairs are (1, 2), (1, 5) and (3, 4).

Walk left to right and keep a `map` from value to how many times it has appeared so far: each $a_i$ pairs with every earlier $M - a_i$. Values need `long long`, and so does the count (up to about $2 \cdot 10^{10}$).
