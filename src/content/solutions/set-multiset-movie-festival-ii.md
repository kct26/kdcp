---
name: Movie Festival II
url: https://cses.fi/problemset/task/1632
lesson: set-multiset
by: topalgo
---

**Idea.** Process the movies by ending time, like the one-person version. Keep a `multiset` with the time each of the $k$ members becomes free (all $0$ at first). For a movie from $a$ to $b$, choose the member who became free most recently but no later than $a$, which is the element just before `upper_bound(a)`: that keeps the members who are free earlier available for other movies. If such a member exists, count the movie and replace their free time by $b$.

**Complexity.** $O(n \log n)$ time.

*Explained from TopAlgo's code, shown below.*
