**Idea.** Look at a visible pair from its lower tower. If the lower tower is on the left, every tower between them is lower than it, so the other tower is exactly the nearest taller tower to its right; the same holds the other way round. Because the heights are distinct, every visible pair is counted exactly once as "a tower and its nearest taller tower on one side". So count, for each tower, whether a taller tower exists on its left, and whether one exists on its right. TopAlgo finds this with a decreasing stack in two passes, left to right and right to left: after popping the lower towers, a non-empty stack means the nearest taller tower exists.

**Complexity.** $O(n)$ time per test.

**Another way.** Keep a stack of heights that is decreasing from bottom to top. A new tower sees every tower it pops, plus the first taller one left on the stack.

*Explained from TopAlgo's code, shown below.*
