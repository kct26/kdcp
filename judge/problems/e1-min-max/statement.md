---
title: Max and Min
session: 7
exam: 1
order: 1
lesson: complexity-sorting
---

Given a list of $n$ integers, find its smallest and its largest value.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the smallest and the largest value on one line, separated by a space.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 10^5$
- $-10^9 \le a_i \le 10^9$

## Sample

```input
2
2
-3 7
5
5 4 3 2 1
```

```output
-3 7
1 5
```

One pass is enough: start the minimum and the maximum from the first element (not from $0$, which breaks when every value is negative or every value is positive) and update them with each new value.
