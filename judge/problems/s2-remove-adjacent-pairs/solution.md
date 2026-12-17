**Idea.** Build the result in a stack of letters. For each new letter, if it equals the top of the stack, the two cancel: pop the top. Otherwise push the letter. The order of removals does not change the final string, and the stack, from bottom to top, is that string.

**Complexity.** $O(|s|)$ time per test.

*Explained from TopAlgo's code, shown below.*
