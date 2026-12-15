---
title: Sweep Line
summary: Turn intervals and geometry into sorted events, and process them from left to right.
---

A **sweep line** moves across the input from left to right and stops only at interesting points, called **events**: an interval starts, an interval ends, a point appears. Between two events nothing changes, so instead of looking at every coordinate you only process $O(n)$ sorted events, keeping a small state such as a counter or a set.

## How it works

Every interval $[l, r]$ becomes two events: $+1$ at $l$ and $-1$ at its end. Sort all events by position and walk through them, adding up the $+1$ and $-1$. The running sum is the number of intervals covering the current position.

```array
time: 2 3 4 5 8 9
event: +1 +1 -1 +1 -1 -1
inside: 1 2 1 2 1 0
hl 2:1 2:3
cap Customers $[5, 8]$, $[2, 4]$, $[3, 9]$ as sorted events. The running count reaches $2$ at most (green).
```

## Steps

### Make events
For each object, create one event where it starts and one where it ends, each with its position and its kind. **Complexity:** $O(n)$.

### Sort events
Sort by position. Decide the order of events at the **same** position carefully: for closed intervals $[l, r]$ that touch at a point, put starts before ends; for half-open intervals, ends before starts. **Complexity:** $O(n \log n)$.

### Sweep with a state
Go through the events and update the state: a counter, a `multiset` of active objects, or a Fenwick tree. Record the answer at each event or between two events. **Complexity:** $O(n)$ times the cost of the state update.

```cpp
vector<pair<int, int>> intervals = {{5, 8}, {2, 4}, {3, 9}};
vector<pair<int, int>> events;   // (time, +1 or -1)
for (auto [l, r] : intervals) events.push_back({l, +1}), events.push_back({r, -1});
sort(events.begin(), events.end());
int inside = 0, best = 0;
for (auto [t, d] : events) best = max(best, inside += d);
cout << best << '\n';   // 2
```

## Example: Restaurant Customers
**Problem.** $n$ customers; customer $i$ arrives at time $a_i$ and leaves at $b_i$ (all times are different). What is the largest number of customers in the restaurant at the same time?

**Idea.** Exactly the counting sweep above: $+1$ at each arrival, $-1$ at each departure, sorted by time. The answer is the largest running sum. $O(n \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> events;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        events.push_back({a, +1});
        events.push_back({b, -1});
    }
    sort(events.begin(), events.end());
    int inside = 0, best = 0;
    for (auto [t, d] : events) {
        inside += d;
        best = max(best, inside);
    }
    cout << best << '\n';
}
```

## Example: Covered Points Count
**Problem.** $n$ segments $[l_i, r_i]$ with integer ends up to $10^{18}$. For each $k$ from $1$ to $n$, count the integer points covered by exactly $k$ segments.

**Idea.** Coordinates are huge, so sweep events instead of points. A segment adds $+1$ at $l$ and $-1$ at $r + 1$ (the first point it no longer covers). Between two consecutive event positions $x$ and $y$ the coverage $c$ is constant, so the $y - x$ points there are added to `cnt[c]`. $O(n \log n)$.

```array
x: 0 1 2 3 4 5 6 7 8
cover: 1 2 2 3 1 1 1 1 1
hl 1:3
cap Segments $[0, 3]$, $[1, 3]$, $[3, 8]$: $6$ points are covered once, $2$ points twice and $1$ point three times.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<long long, int>> events;
    for (int i = 0; i < n; i++) {
        long long l, r;
        cin >> l >> r;
        events.push_back({l, +1});
        events.push_back({r + 1, -1});
    }
    sort(events.begin(), events.end());
    vector<long long> cnt(n + 1, 0);
    int cover = 0;
    for (int i = 0; i < (int)events.size(); i++) {
        if (i > 0) cnt[cover] += events[i].first - events[i - 1].first;   // points since the last event
        cover += events[i].second;
    }
    for (int k = 1; k <= n; k++) cout << cnt[k] << ' ';
    cout << '\n';
}
```

## Common mistakes
- Ties at the same position handled in the wrong order, so touching intervals are counted as overlapping (or not).
- Using $r$ instead of $r + 1$ as the end event for closed integer segments.
- Looping over every coordinate instead of only the events, which is too slow for large coordinates.
- `int` coordinates when they go up to $10^{18}$.

## Problems
- [Restaurant Customers](https://cses.fi/problemset/task/1619) Easy
- [Covered Points Count](https://codeforces.com/problemset/problem/1000/C) Medium
- [Nested Ranges Count](https://cses.fi/problemset/task/2169) Medium
- [Minimum Euclidean Distance](https://cses.fi/problemset/task/2194) Hard
