---
title: Oldest Label
session: 7
exam: 1
order: 3
lesson: queue-deque
---

At the start there are no elements. Each element has a label $c$, and its creation time is the number of the operation that added it. Process $q$ operations in order:

- `1 c`: create a new element with label $c$.
- `2 c`: remove the oldest element (the earliest created) among those that still exist with label $c$.
- `3`: print the label of the oldest element among all elements that still exist, or $-1$ if there is none.

## Input

The first line holds $T$. Each test case starts with a line holding $q$, then $q$ lines, one operation per line.

## Output

For each operation of type `3`, print the answer on its own line.

## Constraints

- $1 \le T \le 10$
- $1 \le q \le 2 \cdot 10^5$
- $-10^6 \le c \le 10^6$
- For every operation `2 c`, at least one element with label $c$ exists.

## Sample

```input
1
8
1 3
1 5
1 3
3
2 3
3
2 5
3
```

```output
3
5
3
```

After `2 3` the first element is gone, so the oldest one is the element with label $5$.

Keep one queue of creation times per label (a `map` from label to `queue`), so `2 c` removes the front of the queue of $c$ in $O(\log q)$. Also keep one queue of all elements in creation order, and mark removed elements in an array by creation time. For `3`, pop removed elements off the front of the big queue until its front still exists. Each element leaves the big queue once, so everything is fast.
