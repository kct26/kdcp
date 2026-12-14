---
title: Closest Twins
session: 6
order: 3
lesson: map-multimap
---

For a list $a_1, \ldots, a_n$, let $D$ be the smallest distance $j - i$ over all pairs $i < j$ with $a_i = a_j$, or $-1$ if all values are different. Process $q$ operations in order:

- `1 i x`: set $a_i$ to $x$.
- `2`: print the current $D$.

## Input

The first line holds $T$. Each test case has a line with $n$ and $q$, a line with $a_1, \ldots, a_n$, then $q$ operation lines.

## Output

For every operation of type 2, print $D$ on its own line.

## Constraints

- $1 \le T \le 10$
- $1 \le n, q \le 2 \cdot 10^5$
- $-10^6 \le a_i, x \le 10^6$, and $1 \le i \le n$

## Sample

```input
2
6 5
4 1 4 2 1 2
2
1 2 4
2
1 2 7
2
3 3
5 6 7
2
1 3 5
2
```

```output
2
1
2
-1
2
```

The closest equal pair is always two neighbouring occurrences of the same value. Keep a `set` of positions for each value (in a `map`) and a `multiset` of the gaps between neighbouring occurrences; an update removes one position and inserts another, changing at most three gaps each time.
