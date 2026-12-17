**Idea.** Turn every value $v$ into the pair $(|x - v|, v)$ and sort the pairs. Pairs compare by their first part and break ties by the second, which is exactly the required order: smaller distance first, and the smaller value first among equal distances. Print the second part of each pair.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
