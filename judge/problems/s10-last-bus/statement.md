---
title: The Last Bus
session: 10
order: 5
lesson: sieve
---

There are $n$ students, and student $i$ has a personality score $a_i$. For a bus capacity $k$, every bus carries between $1$ and $k$ students. All students must ride, each on exactly one bus, and every bus carries exactly $k$ students except at most one bus, which may carry fewer.

The **discord** of a bus whose smallest and largest scores are $x$ and $y$ is $(y - x)^2$. The discord of a plan is the sum over all its buses.

For every $k = 1, 2, \ldots, n$, find the smallest possible discord. The plan is chosen separately for each $k$.

For example, with $a = [100, 2, 201, 1, 200, 3, 202]$ and $k = 3$, the groups $[1, 2, 3]$, $[100]$ and $[200, 201, 202]$ give $(3 - 1)^2 + 0 + (202 - 200)^2 = 8$, the smallest possible.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print $n$ integers on one line: the smallest discord for $k = 1, 2, \ldots, n$.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$
- $1 \le a_i \le 10^9$

## Sample

```input
4
7
100 2 201 1 200 3 202
1
5
4
1 2 3 4
2
1 1000000000
```

```output
0 9411 8 9805 39602 40000 40401
0
0 2 4 9
0 999999998000000001
```

After sorting, each bus should take a block of neighbouring scores. For a given $k$ there are $q = \lfloor n/k \rfloor$ full buses and one smaller bus of $r = n \bmod k$ students, and the only choice is where the small block goes: in front of block $0, 1, \ldots, q$. Moving it one block to the left changes only two buses, so all $q + 1$ placements cost $O(q)$, and summed over all $k$ that is $n/1 + n/2 + \ldots + n/n = O(n \log n)$.
