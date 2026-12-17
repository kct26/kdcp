**Idea.** For a fixed set of points, the best meeting point is a median. Keep the points seen so far in two heaps: a max-heap `pq1` with the lower half and a min-heap `pq2` with the upper half, plus the sum of each half. After inserting a point into the correct half, rebalance so that `pq1` has the same number of points as `pq2` or one more; then its top $m$ is a median. The total walking distance is $m \cdot |L| - \sum L + \sum U - m \cdot |U|$, where $L$ and $U$ are the two halves.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
