**Idea.** $F$ is the largest number of positions sharing the same difference $b_i - a_i$. Keep a count for each difference in a `map`, and a max-heap of these counts with a second heap of counts that are out of date (lazy deletion). An update changes one difference: the old one's count drops by one and the new one's rises by one, so push the outdated counts into the deletion heap and the new counts into the main heap. For a query, pop from both heaps while their tops are equal and print the top.

**Complexity.** $O((n + q) \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
