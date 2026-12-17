**Idea.** Since $a$ is a permutation, store `pos[x]`, the original position of value $x$. Erasing elements does not change the order of the others. Keep two pointers on the values, `low` and `high`, starting at $1$ and $n$, and an array of erased values: skip erased values by moving `low` up and `high` down, and they point at the smallest and largest values left. Keep the positions still present as a doubly linked list (`previous` and `next`).

Each operation: find `low` and `high`, let $l$ and $r$ be the smaller and larger of their positions, remember the positions just before $l$ and just after $r$, walk with `next` from $l$ to $r$ marking every value erased, then link the two remembered positions to each other and count the operation. With one element left, `low` equals `high` and the operation erases it.

**Complexity.** $O(n)$ time per test: the two pointers only move one way, and every element is erased once.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
