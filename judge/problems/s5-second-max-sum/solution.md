**Idea.** Count, for every value, the segments where it is the second largest. Insert the positions into a `set` from the largest value down, with walls at $-1$ and $n$. When value $x$ at position $p$ is inserted, its neighbours in the set are the nearest larger values on each side, at $p_L$ and $p_R$, and the next ones further out are at $p_{LL}$ and $p_{RR}$. Value $x$ is second largest exactly when the segment contains one larger value: either the one at $p_L$, giving $(p_L - p_{LL}) \cdot (p_R - p)$ segments, or the one at $p_R$, giving $(p - p_L) \cdot (p_{RR} - p_R)$ segments. Add $x$ times that count.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
