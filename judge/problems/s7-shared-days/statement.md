---
title: Shared Days Off
session: 7
order: 1
lesson: bitset
---

There are $n$ workers. Worker $i$ is free on $k_i$ different days of the month, numbered from $1$ to $30$.

Choose two different workers so that the number of days on which both of them are free is as large as possible, and print that number.

## Input

The first line holds $T$. Each test case starts with a line holding $n$. Each of the next $n$ lines holds $k_i$ followed by the $k_i$ distinct free days of worker $i$.

## Output

For each test case print the largest number of shared free days over all pairs of workers.

## Constraints

- $1 \le T \le 10$
- $2 \le n \le 5000$, and the sum of $n$ over all test cases is at most $5000$
- $0 \le k_i \le 30$, and every day is between $1$ and $30$

## Sample

```input
2
4
3 1 4 9
4 4 9 10 30
2 9 30
0
3
1 5
1 6
2 7 8
```

```output
2
0
```

In the first case workers 1 and 2 share days 4 and 9, and workers 2 and 3 share days 9 and 30. In the second case no two workers share a day.

Store each worker's days as a `bitset<31>`: the days two workers share are `(a & b).count()`. Trying all $\dfrac{n(n-1)}{2} \approx 1.25 \cdot 10^7$ pairs is fast this way, while comparing the two day lists element by element costs up to $30 \cdot 30$ steps for every pair.
