**Idea.** Writing every clue letter by letter is too slow, because the same position can be covered many times. Each position needs to be written only once, so keep the positions that are still empty in a `set`. For a clue word $t$ starting at position $p$, repeatedly take the first empty position that is at least $p$ (`lower_bound(p)`); while it is still inside the word, write the matching letter and erase it from the set.

**Complexity.** $O((L + c) \log L)$ time per test, where $L$ is the length of the message and $c$ the number of clue positions.

**Another way.** Instead of a `set`, a "next empty position" jump array (like a disjoint set union) finds the next empty position just as well.

*Explained from TopAlgo's code, shown below.*
