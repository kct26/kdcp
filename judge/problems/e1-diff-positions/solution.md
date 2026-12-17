**Idea.** Store each string as a `bitset`. Two strings differ exactly where their XOR has a $1$, so a query is `(a[u] ^ a[v]).count()`, about $m / 64$ machine operations instead of $m$ character comparisons.

**Complexity.** $O(q \cdot m / 64)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
