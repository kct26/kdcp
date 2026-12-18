**Idea.** Try every athlete as the weakest member of the team. Sort the athletes by strength from strongest to weakest. If athlete $i$ is the weakest, the other $k - 1$ members must come before it in this order, and they should be the $k - 1$ cheapest of those. Keep the costs of the chosen ones in a max-heap with their sum: for each new athlete, drop the most expensive cost in the heap, then add athlete $i$'s cost. The value is $a_i$ minus the sum.

**Complexity.** $O(n \log n)$ time per test.

**Notes.** The answer can be about $-2 \cdot 10^{14}$, so use `long long` and do not start the maximum at $0$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
