**Idea.** Keep a stack of positions that are currently "broken", with $-1$ at the bottom as a starting wall. A `(` is pushed as broken for now, because it may still be matched later. For a `)` at position $i$: if the top of the stack is an unmatched `(`, pop it, since that bracket is now matched; everything after the new top up to $i$ is balanced, so update the answer with $i - \mathit{top}$. Otherwise this `)` can never be matched and becomes the new wall, so push $i$.

**Complexity.** $O(n)$ time per test: each position is pushed and popped at most once.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
