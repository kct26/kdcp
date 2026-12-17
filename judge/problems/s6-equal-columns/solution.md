**Idea.** Use prefix sums for every column. Rows $l$ to $r$ are balanced exactly when, between prefix $l - 1$ and prefix $r$, every column grows by the same amount, that is when the differences between neighbouring columns are the same in both prefixes. So turn each prefix into its vector of differences and count equal vectors with a `map`, starting with the empty prefix.

**Complexity.** $O(n \cdot m \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
