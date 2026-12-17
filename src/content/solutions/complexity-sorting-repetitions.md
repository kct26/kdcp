---
name: Repetitions
url: https://cses.fi/problemset/task/1069
lesson: complexity-sorting
by: topalgo
---

**Idea.** Walk through the string keeping the length of the current run of equal letters: it grows by one when a letter equals the previous one and restarts at $1$ otherwise. The answer is the longest run seen.

**Complexity.** $O(n)$ time.

*Explained from TopAlgo's code, shown below.*
