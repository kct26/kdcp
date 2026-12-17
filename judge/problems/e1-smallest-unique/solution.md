**Idea.** Build the answer in a stack, left to right. First record the last position of every letter. Skip a letter that is already in the stack. Otherwise, while the top of the stack is bigger than the new letter and that top letter appears again later, pop it: it can still be taken further on, and putting the smaller letter first makes the result smaller. Then push the new letter.

**Complexity.** $O(|s|)$ time per test: each letter is pushed and popped at most once.

*TopAlgo has no code or written solution for this problem, so the code below is this project's own.*
