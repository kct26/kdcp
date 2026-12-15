---
title: Heap (priority_queue)
summary: Always know the current largest (or smallest) element, with O(log n) updates.
---

A **heap** keeps a collection of numbers so that the largest one can be read at any time, while new numbers arrive and the largest one is removed. In C++ it is `priority_queue`. Use it whenever you repeatedly need "the best element so far": greedy choices, merging, Dijkstra.

## How it works

A heap is a binary tree where every parent is at least as large as its children, so the root is the maximum. It is stored in an array: the children of position $i$ are $2i$ and $2i + 1$.

```tree
(9 (7 (3) (5)) (8 (1)))
hl 9
cap A max-heap: every parent is at least its children, so the maximum $9$ is at the root.
```

```array
index 1
heap: 9 7 8 3 5 1
hl 0
cap The same heap stored as an array: the children of position $2$ (value $7$) are positions $4$ and $5$.
```

`push` adds the new number at the end and swaps it up while it is bigger than its parent. `pop` moves the last number to the root and swaps it down with its bigger child. The tree has height $\log_2 n$, so both take $O(\log n)$.

## Operations

### `priority_queue<int> pq`
Declares an empty **max-heap**: `top()` is the largest element. **Complexity:** $O(1)$.

```cpp
priority_queue<int> pq;
cout << pq.empty() << '\n';   // 1
```

### `pq.push(x)`
Adds `x`. **Complexity:** $O(\log n)$.

```cpp
priority_queue<int> pq;
pq.push(3);
pq.push(9);
pq.push(5);
cout << pq.top() << '\n';   // 9
```

### `pq.top()`
Returns the largest element without removing it. The heap must not be empty. **Complexity:** $O(1)$.

```cpp
priority_queue<int> pq;
for (int x : {4, 1, 7}) pq.push(x);
cout << pq.top() << ' ' << pq.size() << '\n';   // 7 3
```

### `pq.pop()`
Removes the largest element. **Complexity:** $O(\log n)$.

```cpp
priority_queue<int> pq;
for (int x : {4, 1, 7}) pq.push(x);
while (!pq.empty()) {
    cout << pq.top() << ' ';   // 7 4 1
    pq.pop();
}
```

### `priority_queue<int, vector<int>, greater<int>>`
A **min-heap**: `top()` is the smallest element. Another way is to push `-x` into a max-heap. **Complexity:** the same as a max-heap.

```cpp
priority_queue<int, vector<int>, greater<int>> pq;
for (int x : {4, 1, 7}) pq.push(x);
cout << pq.top() << '\n';   // 1
```

### `priority_queue<pair<int, int>>`
Pairs are compared by `first`, then `second`, so a heap of `(priority, id)` pairs gives the item with the best priority. **Complexity:** $O(\log n)$ per `push` and `pop`.

```cpp
priority_queue<pair<int, int>> pq;   // (score, id)
pq.push({50, 1});
pq.push({80, 2});
pq.push({80, 0});
cout << pq.top().second << '\n';   // 2: score 80, and the larger id wins the tie
```

## Example: Add All
**Problem.** Adding two numbers $x$ and $y$ costs $x + y$, and the sum replaces them. Add $n$ numbers together into one with the smallest total cost.

**Idea.** A number that is added early is paid again in every later sum, so the small numbers should be added first. Always take the **two smallest** numbers, add them, pay the sum, and put the sum back. A min-heap gives the two smallest in $O(\log n)$, so the whole process is $O(n \log n)$.

```tree
(10 (6 (3 (1) (2)) (3)) (4))
hl 1 2
cap For $1, 2, 3, 4$: $1 + 2 = 3$, then $3 + 3 = 6$, then $6 + 4 = 10$. Total cost $3 + 6 + 10 = 19$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (cin >> n && n) {
        priority_queue<long long, vector<long long>, greater<long long>> pq;
        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;
            pq.push(x);
        }
        long long cost = 0;
        while (pq.size() > 1) {
            long long a = pq.top(); pq.pop();
            long long b = pq.top(); pq.pop();
            cost += a + b;
            pq.push(a + b);
        }
        cout << cost << '\n';
    }
}
```

## Example: Potions
**Problem.** Potions stand in a row; potion $i$ changes your health by $a_i$ (possibly negative). You start with health $0$, walk from left to right and may drink or skip each potion, but your health must never be negative. Drink as many potions as possible.

**Idea.** Drink every potion. If the health becomes negative, undo the **worst** potion drunk so far (the most negative one): it restores the most health and the count drops by only one. A min-heap of the drunk potions gives the worst one. This is called **greedy with regret**. Each potion is pushed and popped at most once: $O(n \log n)$.

```array
a: 4 -4 1 -3 1 -3
hl 0 2 4 5
hl2 1 3
cap Health goes $4, 0, 1, -2$: give back $-3$. Then $2, -1$: give back $-4$, the worst one drunk. The green potions are kept: $4$ potions.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long health = 0;
    priority_queue<long long, vector<long long>, greater<long long>> drunk;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        health += a;
        drunk.push(a);
        if (health < 0) {   // undo the worst potion
            health -= drunk.top();
            drunk.pop();
        }
    }
    cout << drunk.size() << '\n';
}
```

## Common mistakes
- Forgetting that `priority_queue<int>` is a max-heap. Use `greater<int>` for the smallest element.
- Calling `top()` or `pop()` on an empty heap.
- Expecting to loop over a heap in sorted order: it only gives access to `top()`.
- Using `int` when sums of popped values can exceed $2^{31}$.

## Problems
- [QHEAP1](https://www.hackerrank.com/challenges/qheap1/problem) Easy
- [Add All](https://vjudge.net/problem/UVA-10954) Easy
- [KMIN](https://oj.vnoi.info/problem/kmin) Medium
- [Chef and K Segments](https://www.codechef.com/problems/CHEFKO) Medium
- [Potions (Hard Version)](https://codeforces.com/problemset/problem/1526/C2) Easy
- [Room Allocation](https://cses.fi/problemset/task/1164) Medium
- [Movie Festival II](https://cses.fi/problemset/task/1632) Medium
- [Least Cost Bracket Sequence](https://codeforces.com/problemset/problem/3/D) Hard
- [Buy Low Sell High](https://codeforces.com/problemset/problem/865/D) Hard
- [Powering the Hero (Hard Version)](https://codeforces.com/problemset/problem/1800/C2) Easy
