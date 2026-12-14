---
title: Sum of the Positives
session: 1
order: 6
lesson: complexity-sorting
---

Add up only the elements of the list that are strictly greater than 0. If there are none, the sum is 0.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the sum of the positive elements.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 10^5$
- $-10^6 \le a_i \le 10^6$

## Sample

```input
3
5
3 -1 0 4 -8
3
-2 -2 0
2
1000000 1000000
```

```output
7
0
2000000
```

The total can reach $10^{11}$, which does not fit in `int`: use `long long`.
