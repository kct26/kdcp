---
title: Common Columns
session: 7
order: 4
lesson: bitset
---

You are given a binary table with $n$ rows and $m$ columns. Answer $q$ queries: each query chooses some rows, and you must count the columns where every chosen row has the value 1.

## Input

The first line holds $T$. Each test case starts with a line holding $n$, $m$ and $q$. Each of the next $n$ lines holds one row as a binary string of length $m$. Each of the next $q$ lines holds a query: a number $t$ followed by $t$ distinct row indices (from 1 to $n$).

## Output

For each query print the number of columns in which all chosen rows have a 1.

## Constraints

- $1 \le T \le 3$
- $1 \le n \le 300, 1 \le m \le 4096, 1 \le q \le 20000$
- $1 \le t \le n$, and the sum of $t$ over the queries of one test case is at most $2 \cdot 10^5$

## Sample

```input
1
3 5 3
11101
10111
01111
2 1 2
3 1 2 3
1 3
```

```output
3
2
4
```

Rows 1 and 2 both have 1s in columns 1, 3 and 5. All three rows have 1s in columns 3 and 5.

Store each row as a `bitset<4096>` and answer a query with the AND of the chosen rows, then `count()`. Start from all ones (`set()`), or from the first chosen row, not from an empty bitset: an AND with an empty bitset stays empty. The extra bits past column $m$ are 0 in every row, so the first AND clears them.
