---
name: Shortest Subsequence
url: https://cses.fi/problemset/task/1087
lesson: queue-deque
by: topalgo
---

**Idea.** Build the answer greedily. From the current position, look at the next occurrence of each of `A`, `C`, `G`, `T`. Append the letter whose next occurrence is the farthest, and jump to that position. Every string built so far appears in the DNA, and jumping as far right as possible leaves the shortest remaining part, so it is the hardest for the rest of the answer to appear in it. When some letter no longer occurs after the current position, append it and stop. TopAlgo keeps a queue of the positions of each letter and drops positions already passed.

**Complexity.** $O(n)$ time: every position leaves its queue once.

*Explained from TopAlgo's code, shown below.*
