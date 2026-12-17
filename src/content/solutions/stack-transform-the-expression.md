---
name: Transform the Expression
url: https://www.spoj.com/problems/ONP/
lesson: stack
by: topalgo
---

**Idea.** The expression is fully parenthesised, so every operator belongs to exactly one pair of brackets. Print each letter as soon as it appears, push each operator on a stack, ignore `(`, and at every `)` pop the top operator and print it: its two operands have just been printed.

**Complexity.** $O(|s|)$ per expression.

*Explained from TopAlgo's code, shown below.*
