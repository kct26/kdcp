**Idea.** Simulate it with a `queue` of pairs (number, label). Take the front card: if its number is $1$, write its label to the log; otherwise push the two halves $\lfloor x/2 \rfloor$ and $\lceil x/2 \rceil$ with the same label to the back. A card with number $x$ ends as exactly $x$ cards with number $1$, and creates fewer than $2x$ cards in total, so the simulation is fast enough.

**Complexity.** $O(a_1 + a_2 + \cdots + a_n)$ time per test.

*Explained from TopAlgo's code, shown below.*
