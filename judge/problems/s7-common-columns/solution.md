**Idea.** Store every row as a `bitset<4096>`. Start a query from all ones (`set()`), AND every chosen row into it, and print `count()`. Starting from all ones matters: an empty bitset would stay empty after any AND.

**Complexity.** $O(t \cdot 4096 / 64)$ time per query, where $t$ is the number of chosen rows.

*Explained from TopAlgo's code, shown below.*
