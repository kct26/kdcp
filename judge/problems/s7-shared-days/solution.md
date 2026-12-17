**Idea.** Store each worker's free days as a `bitset<31>`. The days two workers share are `(a & b).count()`, which takes a couple of machine operations, so trying every pair of workers is fast.

**Complexity.** $O(n^2)$ time per test, with a tiny constant.

*Explained from TopAlgo's code, shown below.*
