---
title: Pick the Team
session: 4
order: 6
lesson: heap
---

There are $n$ athletes; athlete $i$ has strength $a_i$ and cost $b_i$. Choose exactly $k$ of them as a team $S$. The value of a team is its weakest strength minus its total cost:

$$
\min_{i \in S} a_i - \sum_{i \in S} b_i.
$$

Find the largest possible value. It can be negative.

## Input

The first line holds $T$. Each test case starts with a line with $n$ and $k$, followed by $n$ lines, the $i$-th containing $a_i$ and $b_i$.

## Output

For each test case print the largest value.

## Constraints

- $1 \le T \le 12$
- $1 \le k \le n \le 2 \cdot 10^5$
- $0 \le a_i, b_i \le 10^9$

## Sample

```input
2
5 2
5 3
4 1
3 2
2 2
1 4
8 1
1000000000 143124892
1000000000 845069960
1000000000 715917550
1000000000 229941324
1000000000 908298729
1000000000 122042694
1000000000 164418107
1000000000 594775235
```

```output
0
877957306
```

In the first case the team of athletes $1$ and $2$ has value $\min(5, 4) - (3 + 1) = 0$, and no team does better. In the second case $k = 1$, so the best single athlete is the one with the smallest cost.

Try every athlete as the **weakest** member of the team. Sort the athletes by strength from strong to weak. When athlete $i$ is the weakest, the other $k - 1$ members must come from the athletes before it, and they should be the $k - 1$ cheapest of them. Keep those in a max-heap of costs with their sum: push each athlete's cost after using it, and pop the largest cost whenever the heap holds more than $k - 1$. The answer can be about $-2 \cdot 10^{14}$, so use `long long` and do not start the maximum at $0$.
