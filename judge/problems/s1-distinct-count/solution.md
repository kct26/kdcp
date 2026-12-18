**Idea.** Sort the list. Equal values now sit next to each other, so each new distinct value starts exactly where $a_i \ne a_{i-1}$. The answer is $1$ (for the first element) plus the number of such positions.

**Complexity.** $O(n \log n)$ time per test, for the sort.

**Notes.** `sort` followed by `unique` does exactly this count.

*Explained from TopAlgo's code, shown below.*
