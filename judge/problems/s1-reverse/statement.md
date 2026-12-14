---
title: Back to Front
session: 1
order: 5
lesson: complexity-sorting
---

Print a list of $n$ integers in reverse order: the last element first and the first element last.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print $a_n, \ldots, a_1$ on one line, separated by spaces.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 10^5$
- $-10^9 \le a_i \le 10^9$

## Sample

```input
2
4
10 -20 30 40
1
8
```

```output
40 30 -20 10
8
```

Store the values in a `vector`, then loop the index from $n - 1$ down to $0$ (or call `reverse`).
