**Idea.** Decide the answer bit by bit from the highest. If at least $k$ of the remaining candidates have the current bit, the answer can have this bit: set it, and keep only those candidates, since any choice without the bit is worse than every choice with it. Otherwise skip the bit and keep all candidates.

**Complexity.** $O(30 \cdot n)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
