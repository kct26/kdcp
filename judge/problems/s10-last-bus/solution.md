**Idea.** Sort the scores. For each $k$, the buses take blocks of neighbouring scores: $\lfloor n/k \rfloor$ blocks of $k$, and one smaller block of $n \bmod k$ students if that is not $0$. Walk over the multiples of $k$ to add up the full blocks, and handle the leftover block separately: TopAlgo first puts it at the end, then moves it one block to the left at a time, where only two buses change, and keeps the smallest total.

**Complexity.** $O(n \log n)$ time per test: $\frac{n}{1} + \frac{n}{2} + \cdots + \frac{n}{n}$ steps over all $k$, plus the sort.

**Notes.** For a given $k$ there are $q = \lfloor n/k \rfloor$ full buses and one small bus of $r = n \bmod k$ students, so the small block has $q + 1$ possible places: in front of block $0, 1, \ldots, q$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
