---
name: Renako Amaori and XOR Game (hard version)
url: https://codeforces.com/problemset/problem/2171/C2
lesson: bit-manipulation
by: topalgo
---

**Idea.** Swapping $a_i$ and $b_i$ never changes the XOR of all $2n$ numbers together. Look at the highest bit where that total XOR is $1$: in the end exactly one player has this bit in their score, and it outweighs all lower bits, so whoever gets it wins. If no bit of the total is $1$, the scores are always equal: a tie. For that bit, only the positions where $a_i$ and $b_i$ differ in it matter, and the last such position decides, because its owner moves last on this bit and can always fix it. So the winner is the player who owns the last position where $a_i$ and $b_i$ differ in that bit: Ajisai on the even positions (counting from $0$), Mai on the odd ones.

**Complexity.** $O(21 \cdot n)$ time per test.

*Explained from TopAlgo's code, shown below.*
