**Idea.** Keep the painted marks in a `set` (starting with $0$ and $n$) and the lengths of all gaps between neighbouring painted marks in a `multiset`. Painting $x$ splits the gap between its two neighbours $l$ and $r$: remove $r - l$ and add $x - l$ and $r - x$. Erasing $x$ does the opposite. The answer after each operation is the largest gap, the last element of the multiset.

**Complexity.** $O(q \log q)$ time per test.

*TopAlgo has no code or written solution for this problem, so the code below is this project's own.*
