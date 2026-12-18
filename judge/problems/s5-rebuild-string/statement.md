---
title: Rebuild the Message
session: 5
order: 2
lesson: set-multiset
---

A lowercase message $s$ was lost, but $n$ clues survive. Each clue is a word $t$ together with a list of starting positions: the word $t$ appears in $s$ starting at each of those positions (positions start at 1). Clues may overlap one another.

The clues never contradict each other, every position of $s$ is covered by at least one clue, and the length of $s$ equals the largest end position of any clue. So $s$ is uniquely determined. Rebuild it.

## Input

The first line holds $T$. Each test case starts with a line containing $n$. Each of the next $n$ lines describes a clue: the word $t$, a number $k$, then $k$ starting positions in increasing order.

## Output

For each test case print the message $s$.

## Constraints

- $1 \le T \le 25$
- $1 \le n \le 10^5$
- Every word is made of lowercase letters; in one test case the total length of all words is at most $10^6$, the total of all $k$ is at most $10^6$, and $|s| \le 10^6$
- Every starting position is between $1$ and $10^6$

## Sample

```input
2
2
ab 2 1 4
bca 1 2
1
z 3 1 2 3
```

```output
abcab
zzz
```
