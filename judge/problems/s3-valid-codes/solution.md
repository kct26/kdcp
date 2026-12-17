**Idea.** Generate the codes in order with a queue, like a breadth first search. Start with `1`, `2`, `3`. Each time a code is taken from the front, append each digit that differs from its last digit, in increasing order, and push the new codes to the back. Shorter codes come out before longer ones, and codes of the same length come out in dictionary order, because their parents came out in that order and each parent adds its children in digit order. The $k$-th code taken from the front is the answer.

**Complexity.** $O(k \cdot L)$ time per test, where $L$ is the length of the answer (about $\log_2 k$), for copying the strings.

*Explained from TopAlgo's code, shown below.*
