**Idea.** Store every string as a `bitset<4096>`. A query is the OR of the chosen bitsets, and the answer is its `count()`.

**Complexity.** $O(t \cdot 4096 / 64)$ time per query, where $t$ is the number of chosen strings.

**Notes.** Checking every position against every chosen string costs $t \cdot m$ per query, $64$ times more.

*Explained from TopAlgo's code, shown below.*
