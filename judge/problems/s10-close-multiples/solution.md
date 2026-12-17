**Idea.** Let $V = \max(a)$, and sort the list. Store `list_position[x]`, the positions of the elements equal to $x$. For each $d$, walk through the multiples $d, 2d, 3d, \ldots$ and collect the elements with those values: they come out already sorted. On this list, use two pointers: for each $i$, move $j$ forward until the value at $i$ minus the value at $j$ is at most $k$, and the answer is the largest $i - j + 1$.

**Complexity.** $O(n + V \log V)$ time and $O(n + V)$ memory per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
