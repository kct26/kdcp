**Idea.** Store each worker's free days as a `bitset<31>`. The days two workers share are `(a & b).count()`, which takes a couple of machine operations, so trying every pair of workers is fast.

**Complexity.** $O(n^2)$ time per test, with a tiny constant.

**Notes.** There are about $1.25 \cdot 10^7$ pairs. Comparing the two day lists element by element would cost up to $30 \cdot 30$ steps for every pair.

*Explained from TopAlgo's code, shown below.*
