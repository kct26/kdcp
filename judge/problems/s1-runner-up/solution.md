**Idea.** Sort the list in increasing order, so the maximum is the last element. Walk from the second to last element towards the front: the first value that differs from the maximum is the largest value strictly below it, which is the answer. If every element equals the maximum, no such value exists and the answer is `-1`.

**Complexity.** $O(n \log n)$ time per test, for the sort.

*Explained from TopAlgo's code, shown below.*
