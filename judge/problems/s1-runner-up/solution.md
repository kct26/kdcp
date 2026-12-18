**Idea.** Sort the list in increasing order, so the maximum is the last element. Walk from the second to last element towards the front: the first value that differs from the maximum is the largest value strictly below it, which is the answer. If every element equals the maximum, no such value exists and the answer is `-1`.

**Complexity.** $O(n \log n)$ time per test, for the sort.

**Notes.** Copies of the maximum do not count as the runner-up.

**Another way.** A single pass that tracks the two best distinct values works in $O(n)$, without sorting.

*Explained from TopAlgo's code, shown below.*
