---
title: Closest to X First
session: 1
order: 4
lesson: complexity-sorting
---

Reorder a list of $n$ integers by how far each one is from a target value $x$: a smaller distance $|a_i - x|$ comes first. When two values are equally far from $x$, the smaller value comes first.

## Input

The first line holds $T$. Each test case has a line with $n$ and $x$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the reordered list on one line, separated by spaces.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 10^5$
- $-10^9 \le x, a_i \le 10^9$

## Sample

```input
2
5 3
1 5 3 4 2
4 -1
-3 1 -1 0
```

```output
3 2 4 1 5
-1 0 -3 1
```

Use a custom comparator. $|a_i - x|$ can reach $2 \cdot 10^9$, just under the `int` limit, so `long long` is the safe choice.
