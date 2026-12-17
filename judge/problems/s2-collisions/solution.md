**Idea.** Scan from left to right and keep the survivors in a stack. A positive number is pushed, since nothing to its left can hit it. A negative number $x$ fights the positive numbers on top of the stack: pop every positive top smaller than $|x|$. Then, if the top is a positive number equal to $|x|$, both disappear (pop it, and $x$ is not pushed); if the top is a larger positive number, $x$ disappears; and if the stack is empty or its top is negative, $x$ survives and is pushed. At the end the stack, from bottom to top, is the final row.

**Complexity.** $O(n)$ time per test: each number is pushed and popped at most once.

*Explained from TopAlgo's code, shown below.*
