**Idea.** For type $1$, read the binary string from left to right starting from $0$: each digit $b$ turns the value $v$ into $2v + b$. For type $2$, repeatedly take $x \bmod 2$ as the next digit and divide $x$ by $2$; the digits come out from the lowest bit to the highest, so reverse them before printing. Print $0$ directly for $x = 0$. Every value is below $2^{60}$, so `long long` is enough.

**Complexity.** $O(60 \cdot q)$ time per test.

**Notes.** Values reach $2^{60}$, so everything must be `long long`, and bit shifts must start from `1LL`, not `1`.

**Another way.** To print $x$, test bits $59$ down to $0$ with `x >> b & 1` and start writing from the first $1$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
