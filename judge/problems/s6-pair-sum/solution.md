**Idea.** Go from left to right and keep a `map` from value to how many times it has appeared so far. The current $a_i$ pairs with every earlier element equal to $M - a_i$, so add that count, then count $a_i$ itself.

**Complexity.** $O(n \log n)$ time per test.

**Notes.** Values need `long long`, and so does the count, which can reach about $2 \cdot 10^{10}$.

*Explained from TopAlgo's code, shown below.*
