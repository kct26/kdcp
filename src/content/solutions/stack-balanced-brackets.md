---
name: Stacks: Balanced Brackets
url: https://www.hackerrank.com/challenges/ctci-balanced-brackets/problem
lesson: stack
by: topalgo
---

**Idea.** Push every opening bracket. For a closing bracket, the top of the stack must be the matching opening bracket: pop it; if the stack is empty or holds a different bracket, the string is not balanced. At the end the stack must be empty.

**Complexity.** $O(|s|)$ per string.

*Explained from TopAlgo's code, shown below.*
