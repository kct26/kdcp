**Idea.** Store every row as a `bitset<4096>`. Start a query from all ones (`set()`), AND every chosen row into it, and print `count()`. Starting from all ones matters: an empty bitset would stay empty after any AND.

**Complexity.** $O(t \cdot 4096 / 64)$ time per query, where $t$ is the number of chosen rows.

**Notes.** The extra bits past column $m$ are $0$ in every row, so the first AND clears them.

*Explained from TopAlgo's code, shown below.*
