**Idea.** Bits do not affect each other in an AND, so handle each bit on its own. For bit $b$, walk from left to right and keep the length of the run of consecutive elements ending here that all have bit $b$. Exactly that many segments ending here have bit $b$ in their AND, so add run length times $2^b$.

**Complexity.** $O(30 \cdot n)$ time per test.

**Notes.** The sum can reach about $5 \cdot 10^{18}$, which still fits in `long long`.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
