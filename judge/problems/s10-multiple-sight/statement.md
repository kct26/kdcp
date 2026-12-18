---
title: Multiples in Sight
session: 10
order: 4
lesson: sieve
---

You are given $n$ integers $a_1, \ldots, a_n$. For every integer $d$ from $1$ to $\max(a)$, look at every position $i$ where $a_i$ is divisible by $d$, and find the smallest position $j$ such that:

- $i < j \le n$;
- $a_j$ is divisible by $d$;
- $a_j > a_i$.

If such a $j$ exists, the pair $(d, i)$ scores $j - i$ points; otherwise it scores $0$. Print the total score over all pairs $(d, i)$.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the total score.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 10^5$
- $1 \le a_i \le 10^5$

## Sample

```input
2
7
2 3 4 6 2 12 4
1
1
```

```output
21
0
```
