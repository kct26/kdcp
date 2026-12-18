**Idea.** The closest equal pair is always two neighbouring occurrences of the same value. Keep, for every value, the `set` of its positions (in a `map`), and a min-heap of all gaps between neighbouring occurrences, with a second heap of gaps that were deleted (lazy deletion). When position $p$ changes value, in the old value's set the gaps $(\mathit{prev}, p)$ and $(p, \mathit{next})$ disappear and $(\mathit{prev}, \mathit{next})$ appears; in the new value's set the opposite happens. For a query, pop from both heaps while their tops are equal; then the top of the first heap is the answer, or $-1$ if it is empty.

**Complexity.** $O((n + q) \log n)$ time per test.

**Another way.** Instead of two heaps, keep the gaps in one `multiset`: an update removes one position and inserts another, changing at most three gaps each time, and the answer is its smallest element.

*Explained from TopAlgo's code, shown below.*
