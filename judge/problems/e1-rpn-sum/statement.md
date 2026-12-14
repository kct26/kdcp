---
title: Postfix Sum
session: 7
exam: 1
order: 7
lesson: stack
---

In **reverse Polish notation** (postfix notation) an operator is written after its two operands instead of between them. For example, the usual expression $(3 + 5) + (2 + 4)$ is written as `3 5 + 2 4 + +`, and its value is $14$. You are given a valid expression in this notation that uses only non-negative integers and `+`. Compute its value.

## Input

The first line holds $T$. Each test case has a line with $n$, the number of tokens, then a line with the $n$ tokens separated by spaces. Each token is a non-negative integer or `+`.

## Output

For each test case print the value of the expression.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$
- Every number is between $0$ and $10^9$

## Sample

```input
4
7
3 5 + 2 4 + +
5
10 20 30 + +
7
1 2 + 3 + 4 +
1
100
```

```output
14
60
10
100
```

Read the tokens one by one with a stack. A number is pushed. A `+` pops the top two values and pushes their sum. At the end the stack holds exactly the value of the expression. Read each token as a `string`, and keep the values in `long long`: the result can reach about $10^{14}$.
