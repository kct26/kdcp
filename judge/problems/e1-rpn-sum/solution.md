**Idea.** Read the tokens from left to right with a stack. A number is pushed. A `+` pops the top two values and pushes their sum. At the end the stack holds a single value, the answer. Use `long long`, since the result can exceed the `int` range.

**Complexity.** $O(n)$ time per test.

**Notes.** Read each token as a `string`, since a token is either a number or `+`. The result can reach about $10^{14}$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
