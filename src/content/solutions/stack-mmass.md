---
name: MMASS
url: https://oj.vnoi.info/problem/mmass
lesson: stack
by: topalgo
---

**Idea.** Evaluate the formula with a stack of masses. An atom pushes its mass ($12$, $1$ or $16$). A `(` pushes a marker $0$. A `)` pops and adds up masses until it reaches the marker, then pushes that sum as the mass of the whole group. A digit multiplies the mass on top of the stack (the atom or group just before it). At the end, the answer is the sum of everything left on the stack.

**Complexity.** $O(|s|)$ time.

*Explained from TopAlgo's code, shown below.*
