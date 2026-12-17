**Idea.** Every rise applies to all tanks at once, so do not update the tanks one by one. A rise of $x$ for everyone is the same as lowering the limit by $x$: keep the limit $K$ minus all rises so far, and store each new tank's level minus the rises that happened before it arrived. Then the tank with the highest stored level is always the first to reach the limit, so keep the tanks in a max-heap. After each event, while the top reaches the current limit, remove it, count it, and lower the limit by its splash (everyone else rises by it).

**Complexity.** $O(n \log n)$ time per test: each tank is pushed and popped at most once.

*Explained from TopAlgo's code, shown below.*
