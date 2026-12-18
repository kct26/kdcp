**Idea.** XOR has $x \oplus x = 0$ and $x \oplus 0 = x$, and the order does not matter. So when you XOR the whole list, every value that appears an even number of times cancels out, and only the value that appears an odd number of times is left. Use `long long`, since the values go up to $10^{18}$.

**Complexity.** $O(n)$ time and $O(1)$ extra memory per test.

**Notes.** This needs no sorting and no `map`.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
