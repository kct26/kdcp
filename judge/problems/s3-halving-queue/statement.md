---
title: Split Until One
session: 3
order: 3
lesson: queue-deque
---

A queue initially holds $n$ cards. Card $i$ shows the positive number $a_i$ and carries the label $i$, and the cards stand in order $1, 2, \ldots, n$ from front to back.

Repeat until the queue is empty: take the card at the front.

- If its number is 1, write its label at the end of a log.
- Otherwise, with number $x > 1$, split it into two cards with the same label: first one with $\left\lfloor \dfrac{x}{2} \right\rfloor$, then one with $\left\lceil \dfrac{x}{2} \right\rceil$. Both go to the back of the queue in that order.

Print the log.

For example, with numbers `3 2`: card 1 (3) splits into 1 and 2; card 2 (2) splits into 1 and 1; then the cards 1, 2, 1, 1, and so on reach the front, and the log reads `1 2 2 1 1`.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the log on one line, labels separated by spaces.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 2 \cdot 10^5$
- $a_i \ge 1$ and $a_1 + \cdots + a_n \le 2 \cdot 10^5$ in each test case

## Sample

```input
2
2
3 2
3
1 1 4
```

```output
1 2 2 1 1
1 2 3 3 3 3
```

A card with number $x$ produces exactly $x$ log entries and fewer than $2x$ cards in total, so simulating with a `queue` is fast enough.
