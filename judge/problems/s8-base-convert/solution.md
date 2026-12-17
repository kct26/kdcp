**Idea.** For type $1$, read the binary string from left to right starting from $0$: each digit $b$ turns the value $v$ into $2v + b$. For type $2$, repeatedly take $x \bmod 2$ as the next digit and divide $x$ by $2$; the digits come out from the lowest bit to the highest, so reverse them before printing. Print $0$ directly for $x = 0$. Every value is below $2^{60}$, so `long long` is enough.

**Complexity.** $O(60 \cdot q)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
