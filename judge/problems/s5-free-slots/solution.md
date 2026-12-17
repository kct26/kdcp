**Idea.** Keep the free spots in a `set`. For `1 l r`, `lower_bound(l)` gives the smallest free spot that is at least $l$: if it exists and is at most $r$, print it and erase it, otherwise print $-1$. For `2 x`, insert $x$ back.

**Complexity.** $O((n + q) \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
