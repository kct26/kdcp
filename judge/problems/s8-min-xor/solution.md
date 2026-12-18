**Idea.** If $a < b < c$, then $a \oplus c \ge b \oplus c$ or $a \oplus c \ge a \oplus b$: numbers that are closer share a longer common prefix of bits, which becomes $0$ after the XOR. So after sorting, the best pair is always two neighbours. Sort the list and take the smallest XOR of neighbouring elements.

**Complexity.** $O(n \log n)$ time per test.

**Notes.** Taking the pair with the smallest difference is not enough: $7$ and $8$ differ by $1$, but $7 \oplus 8 = 15$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
