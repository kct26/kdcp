---
name: VCA
url: https://oj.vnoi.info/problem/olp_ct20_vca
lesson: two-pointers
by: topalgo
---

**Idea.** Deleting from either end is free, so first choose the part of the string to keep, a substring, and then delete inside it every letter beyond $k$ of each kind: that costs its length minus $3k$, and it works only if the substring has at least $k$ of each letter. So find the shortest substring with at least $k$ `V`, $k$ `C` and $k$ `A`. Use two pointers: move the right end forward, and drop the left letter while its count in the window is above $k$. When all three counts reach $k$, update the answer with the length minus $3k$. Print $-1$ if it never happens.

**Complexity.** $O(|s|)$ time.

*Explained from TopAlgo's code, shown below.*
