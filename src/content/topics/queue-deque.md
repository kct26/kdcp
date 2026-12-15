---
title: Queue & Deque
summary: First in, first out, and the sliding window minimum with a monotonic deque.
---

A **queue** is a line of people: you join at the back and leave from the front, so the first element added is the first one out. A **deque** (double-ended queue) lets you add and remove at both ends. Use them for simulations, BFS, and sliding windows.

## How it works

A queue has two ends. `push` adds at the back, `pop` removes from the front. A deque has `push_back`, `push_front`, `pop_back` and `pop_front`. All of these take $O(1)$.

```array
q: 4 9 2 7
hl 0
hl2 3
ptr 0 front
ptr 3 back
cap A queue after `push(4)`, `push(9)`, `push(2)`, `push(7)`: `pop()` removes $4$, the oldest element.
```

## Operations

### `queue<int> q`
Declares an empty queue. **Complexity:** $O(1)$.

```cpp
queue<int> q;
cout << q.empty() << '\n';   // 1
```

### `q.push(x)` / `q.pop()`
Adds `x` at the back, or removes the front element. **Complexity:** $O(1)$.

```cpp
queue<int> q;
q.push(4);
q.push(9);
q.pop();                      // removes 4
cout << q.front() << '\n';    // 9
```

### `q.front()` / `q.back()`
Returns the oldest or the newest element. The queue must not be empty. **Complexity:** $O(1)$.

```cpp
queue<int> q;
q.push(1);
q.push(2);
q.push(3);
cout << q.front() << ' ' << q.back() << '\n';   // 1 3
```

### `deque<int> d`
A deque also allows `push_front`, `pop_back` and `d[i]`. **Complexity:** $O(1)$ for each.

```cpp
deque<int> d;
d.push_back(2);
d.push_back(3);
d.push_front(1);     // 1 2 3
d.pop_back();        // 1 2
cout << d.front() << ' ' << d.back() << ' ' << d[1] << '\n';   // 1 2 2
```

### `size()` / `empty()`
The number of elements and whether there are none. **Complexity:** $O(1)$.

```cpp
deque<int> d = {5, 6};
cout << d.size() << ' ' << d.empty() << '\n';   // 2 0
```

## Example: Josephus Problem
**Problem.** Children $1, \ldots, n$ stand in a circle. Going around, every second child is removed. Print the children in the order they are removed.

**Idea.** Put all children in a queue. Moving the front child to the back means "skip this child"; popping it means "remove it". Repeat: skip one, remove one. Each child is moved or removed $O(1)$ times per round, and the queue shrinks by one every two steps, so the total is $O(n)$.

```array
q: 1 2 3 4 5
hl2 0
hl 1
cap Child $1$ is skipped (moved to the back), child $2$ is removed. Then $3$ is skipped and $4$ is removed, and so on: $2, 4, 1, 5, 3$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    queue<int> q;
    for (int i = 1; i <= n; i++) q.push(i);
    while (!q.empty()) {
        q.push(q.front());   // skip one child
        q.pop();
        cout << q.front() << ' ';   // remove the next one
        q.pop();
    }
    cout << '\n';
}
```

## Example: Sliding Window Minimum
**Problem.** For an array $a$ of length $n$ and a window length $k$, print the minimum of every window $a_i, \ldots, a_{i + k - 1}$.

**Idea.** Keep a deque of positions whose values **increase** from front to back. When $a_i$ arrives, pop from the back every position with a value $\ge a_i$: it is older and not smaller, so it can never be a window minimum again. Push $i$. Then pop from the front the position that has left the window. The front is now the minimum of the window. Each position enters and leaves once, so the total is $O(n)$.

```array
index 0
a: 4 2 12 3 8 5
range 2 4 window
hl 3
ptr 4 i
cap Window $[12, 3, 8]$: the deque holds positions $3, 4$ (values $3, 8$); $12$ was popped from the back when $3$ arrived. The minimum is $3$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    deque<int> dq;   // positions, values increasing from front to back
    for (int i = 0; i < n; i++) {
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();   // left the window
        if (i >= k - 1) cout << a[dq.front()] << ' ';
    }
    cout << '\n';
}
```

## Common mistakes
- Calling `front()` or `pop()` on an empty queue.
- Storing values instead of positions in the sliding window deque: then you cannot tell when an element has left the window.
- Popping from the wrong end: old elements leave from the front, dominated elements from the back.
- Using `vector::erase(v.begin())` as a queue: it costs $O(n)$ per call.

## Problems
- [That is Your Queue](https://vjudge.net/problem/UVA-12207) Easy
- [MINK](https://oj.vnoi.info/problem/mink) Easy
- [Shortest Subsequence](https://cses.fi/problemset/task/1087) Medium
- [Chimpanzini Bananini](https://codeforces.com/problemset/problem/2094/G) Medium
- [Josephus Problem I](https://cses.fi/problemset/task/2162) Easy
- [Permutation Minimization by Deque](https://codeforces.com/problemset/problem/1579/E1) Easy
- [Array Optimization by Deque](https://codeforces.com/problemset/problem/1579/E2) Medium
- [Maximum Subarray Sum II](https://cses.fi/problemset/task/1644) Medium
- [Candies](https://atcoder.jp/contests/dp/tasks/dp_m) Medium
