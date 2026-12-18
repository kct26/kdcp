**Idea.** Sort the villages by coordinate. Move the right end forward one village at a time and add its people. While the total is at least $S$, the segment from the leftmost kept village to the right end is valid: record its length, then drop the leftmost village. All numbers of people are positive, so every best segment is looked at by this two pointer scan.

**Complexity.** $O(n \log n)$ time per test, for the sort.

**Notes.** A best segment can always start and end at villages. The sums reach $2 \cdot 10^{14}$, so use `long long`.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
