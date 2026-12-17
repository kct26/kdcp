**Idea.** Mark the positions of the 1s and the 0s of $s$ in two bitsets. Keep a bitset `f` where bit $l$ means "the piece starting at $l$ still matches", starting with every bit set. For each character $t_j$, the piece starting at $l$ needs $s_{l+j} = t_j$, which is the bitset of that character shifted right by $j$; so do `f &= (one >> j)` or `f &= (zero >> j)`. At the end, count the set bits among the valid starts.

**Complexity.** $O(n \cdot k / 64)$ time per test.

*Explained from TopAlgo's code, shown below.*
