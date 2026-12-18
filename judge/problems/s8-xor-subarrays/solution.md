**Idea.** Let $p_i$ be the XOR of the first $i$ elements, with $p_0 = 0$. The segment $[l, r]$ has XOR $p_r \oplus p_{l-1}$, so it equals $k$ exactly when $p_{l-1} = p_r \oplus k$. Walk from left to right with a `map` counting the prefix values seen so far (starting with one $p_0 = 0$), and at each $r$ add the count of $p_r \oplus k$.

**Complexity.** $O(n \log n)$ time per test.

**Notes.** The answer can reach about $2 \cdot 10^{10}$, so use `long long`.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
