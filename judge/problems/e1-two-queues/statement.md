---
title: Two Queues
session: 7
exam: 1
order: 2
lesson: queue-deque
---

There are $n$ jobs. Job $i$ has the label $i$ and starts with the value $a_i$. At the start, queue $A$ holds the jobs in order $1, 2, \ldots, n$ and queue $B$ is empty. Repeat until both queues are empty:

- Take the job at the front of $A$ if $A$ is not empty; otherwise take the job at the front of $B$. Say its label is $id$ and its value is $x$.
- If $x = 1$, print $id$; the job is finished.
- If $x > 1$ and $x$ is even, put the job with value $\dfrac{x}{2}$ at the back of $B$.
- If $x > 1$ and $x$ is odd, put the job with value $x - 1$ at the back of $A$.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the $n$ labels, in the order they are printed, on one line.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 2 \cdot 10^5$
- $1 \le a_i \le 10^9$

## Sample

```input
1
3
2 3 1
```

```output
3 1 2
```

Job 1 (value $2$) goes to $B$ with value $1$; job 2 (value $3$) goes back to $A$ with value $2$; job 3 finishes. Then job 2 moves to $B$ with value $1$, $A$ is empty, and $B$ finishes job 1, then job 2.

Just simulate with two `queue`$s$ of (label, value) pairs. A value is halved at least every second step, so each job takes at most about $60$ steps, about $1.2 \cdot 10^7$ steps in total.
