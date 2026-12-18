**Idea.** Let $V = \max(a)$, and sort the list. Store `list_position[x]`, the positions of the elements equal to $x$. For each $d$, walk through the multiples $d, 2d, 3d, \ldots$ and collect the elements with those values: they come out already sorted. On this list, use two pointers: for each $i$, move $j$ forward until the value at $i$ minus the value at $j$ is at most $k$, and the answer is the largest $i - j + 1$.

**Complexity.** $O(n + V \log V)$ time and $O(n + V)$ memory per test.

**Another way.** Count how many times each value appears with `cnt[v]`, and for each $d$ walk over the multiples $d, 2d, 3d, \ldots$ in increasing order with a sliding window: add `cnt[v]` for the new multiple $v$, and drop multiples from the left while $v$ minus the leftmost multiple is more than $k$. Trying every $d$ from $2$ to the largest value $M$ visits $\dfrac{M}{2} + \dfrac{M}{3} + \ldots \approx M \ln M$ multiples, the same sum as in the sieve.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
