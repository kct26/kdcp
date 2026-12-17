**Idea.** Handle each bit $b$ on its own. Let $c_0$ and $c_1$ be how many numbers have bit $b$ equal to $0$ and to $1$. A pair has bit $b$ in its OR unless both numbers miss it, so $c_0 \cdot c_1 + \frac{c_1 (c_1 - 1)}{2}$ pairs have it. Add that count times $2^b$.

**Complexity.** $O(30 \cdot n)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
