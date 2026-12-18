**Idea.** Handle each bit $b$ on its own. Let $c_0$ and $c_1$ be how many numbers have bit $b$ equal to $0$ and to $1$. A pair has bit $b$ in its OR unless both numbers miss it, so $c_0 \cdot c_1 + \frac{c_1 (c_1 - 1)}{2}$ pairs have it. Add that count times $2^b$.

**Complexity.** $O(30 \cdot n)$ time per test.

**Notes.** The sum can reach about $5.4 \cdot 10^{18}$, which still fits in `long long`.

**Another way.** Count the pairs that miss the bit instead: if $z$ numbers miss bit $b$, then $\frac{z(z-1)}{2}$ of the $\frac{n(n-1)}{2}$ pairs miss it, and every other pair adds $2^b$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
