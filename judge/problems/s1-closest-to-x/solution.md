**Idea.** Turn every value $v$ into the pair $(|x - v|, v)$ and sort the pairs. Pairs compare by their first part and break ties by the second, which is exactly the required order: smaller distance first, and the smaller value first among equal distances. Print the second part of each pair.

**Complexity.** $O(n \log n)$ time per test.

**Notes.** $|a_i - x|$ can reach $2 \cdot 10^9$, just under the `int` limit, so `long long` is the safe choice. Sorting with a custom comparator works too.

*Explained from TopAlgo's code, shown below.*
