---
title: Keep Each Letter Once
session: 7
exam: 1
order: 8
lesson: stack
---

You are given a string $s$ of lowercase letters. Delete some characters so that every letter that occurs in $s$ is left exactly once, keeping the order of the remaining characters. Among all possible results, print the smallest one in dictionary order.

Dictionary order compares the first characters of two strings; the string with the smaller character comes first. If they are equal, compare the second characters, and so on. For example `abc` comes before `abd`, and `aaab` comes before `aaea`.

## Input

The first line holds $T$. Each test case is one line containing $s$.

## Output

For each test case print the smallest result.

## Constraints

- $1 \le T \le 30$
- $1 \le |s| \le 2 \cdot 10^5$

## Sample

```input
3
bcabc
cbacdcbc
aaaa
```

```output
abc
acdb
a
```

Build the answer in a stack, left to right. Skip a letter that is already in the stack. Otherwise, while the top of the stack is bigger than the new letter **and that top letter appears again later**, pop it: it can be taken again further on, and putting the smaller letter first makes the result smaller. Then push the new letter. Precompute the last position of every letter to answer "appears again later" in $O(1)$.
