---
title: Best Shift
session: 6
order: 5
lesson: map-multimap
---

Two lists $a$ and $b$ each have $n$ integers. For an integer $x$, let $f(x)$ be the number of positions $i$ with $a_i + x = b_i$, and let $F$ be the largest $f(x)$ over all integers $x$. Process $q$ operations in order:

- `1 i x`: set $a_i$ to $x$.
- `2 i x`: set $b_i$ to $x$.
- `3`: print the current $F$.

## Input

The first line holds $T$. Each test case has a line with $n$ and $q$, a line with $a_1, \ldots, a_n$, a line with $b_1, \ldots, b_n$, then $q$ operation lines.

## Output

For every operation of type 3, print $F$ on its own line.

## Constraints

- $1 \le T \le 10$
- $1 \le n, q \le 2 \cdot 10^5$
- $-10^6 \le a_i, b_i, x \le 10^6$, and $1 \le i \le n$

## Sample

```input
1
3 5
1 5 2
4 8 6
3
2 3 5
3
1 1 0
3
```

```output
2
3
2
```

At first the differences $b_i - a_i$ are $3, 3, 4$, so $x = 3$ matches two positions.

$F$ is the highest frequency among the differences $d_i = b_i - a_i$. Keep a count for each difference and a count of how many differences have each frequency; the maximum can only drop by one per update.
