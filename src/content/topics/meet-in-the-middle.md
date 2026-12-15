---
title: Meet in the Middle
summary: Split the input in half, list all choices of each half, and combine the two lists.
---

Trying all $2^n$ subsets is fine for $n \le 20$ but hopeless for $n = 40$. **Meet in the middle** splits the items into two halves of $20$, lists the $2^{20} \approx 10^6$ subsets of each half, and then combines the two lists with sorting and binary search or two pointers. That is about $2 \cdot 2^{n/2}$ work instead of $2^n$.

## How it works

Every subset of all items is a subset of the left half joined with a subset of the right half. So a question like "how many subsets have sum $x$?" becomes "how many pairs (left sum $a$, right sum $b$) have $a + b = x$?". For each $a$, count the $b = x - a$ in the sorted right list.

```array
left: 0 1 2 3
right: 0 2 3 5
hl 0:0 1:3 0:2 1:2 0:3 1:1
cap Items $1, 2 \mid 3, 2$ with $x = 5$: the pairs $0 + 5$, $2 + 3$ and $3 + 2$ give $3$ subsets.
```

## Steps

### Split
Put the first $\lfloor n/2 \rfloor$ items in one half and the rest in the other.

### List each half
Compute the sums of all subsets of a half: for each mask, or by doubling a list (each item makes a copy of the list with the item added). **Complexity:** $O(2^{n/2})$ per half.

```cpp
vector<long long> items = {3, 2};
vector<long long> sums = {0};
for (long long x : items) {
    int k = sums.size();
    for (int i = 0; i < k; i++) sums.push_back(sums[i] + x);   // the old sums, plus x
}
for (long long s : sums) cout << s << ' ';   // 0 3 2 5
```

### Combine
Sort one list. For each value of the other list, find the matching values with binary search (`equal_range`), or walk both sorted lists with two pointers. **Complexity:** $O(2^{n/2} \cdot n)$.

```cpp
vector<long long> L = {0, 1, 2, 3}, R = {0, 3, 2, 5};
long long x = 5, count = 0;
sort(R.begin(), R.end());
for (long long a : L) {
    auto [lo, hi] = equal_range(R.begin(), R.end(), x - a);
    count += hi - lo;
}
cout << count << '\n';   // 3
```

## Example: Meet in the Middle
**Problem.** Given $n \le 40$ numbers and a target $x$, count the subsets whose sum is exactly $x$.

**Idea.** List the subset sums of both halves (up to $2^{20}$ each) and sort both. Then walk the left list upward and the right list downward with two pointers: when $a + b = x$, count how many times each of the two values repeats and multiply. $O(2^{n/2} \cdot n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<long long> subsetSums(const vector<long long>& items) {
    vector<long long> sums = {0};
    for (long long x : items) {
        int k = sums.size();
        for (int i = 0; i < k; i++) sums.push_back(sums[i] + x);
    }
    sort(sums.begin(), sums.end());
    return sums;
}

int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<long long> a(n);
    for (auto& v : a) cin >> v;
    vector<long long> L = subsetSums(vector<long long>(a.begin(), a.begin() + n / 2));
    vector<long long> R = subsetSums(vector<long long>(a.begin() + n / 2, a.end()));
    long long count = 0;
    int i = 0, j = (int)R.size() - 1;
    while (i < (int)L.size() && j >= 0) {
        long long s = L[i] + R[j];
        if (s < x) i++;
        else if (s > x) j--;
        else {
            long long ci = 0, cj = 0, a0 = L[i], b0 = R[j];
            while (i < (int)L.size() && L[i] == a0) i++, ci++;
            while (j >= 0 && R[j] == b0) j--, cj++;
            count += ci * cj;
        }
    }
    cout << count << '\n';
}
```

## Example: Maximum Subsequence
**Problem.** Given $n \le 35$ numbers and $m$, choose a subset whose sum modulo $m$ is as large as possible.

**Idea.** List the subset sums of each half modulo $m$, and sort the right list. For a left value $a$, the best partner is the largest right value $b$ with $a + b < m$, found by binary search. A pair with $a + b \ge m$ is never better: $a + b - m$ is smaller than $a$, and $a$ alone is already a candidate (paired with the empty subset, $b = 0$). $O(2^{n/2} \cdot n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<long long> sumsMod(const vector<long long>& items, long long m) {
    vector<long long> sums = {0};
    for (long long x : items) {
        int k = sums.size();
        for (int i = 0; i < k; i++) sums.push_back((sums[i] + x) % m);
    }
    return sums;
}

int main() {
    int n;
    long long m;
    cin >> n >> m;
    vector<long long> a(n);
    for (auto& v : a) cin >> v;
    vector<long long> L = sumsMod(vector<long long>(a.begin(), a.begin() + n / 2), m);
    vector<long long> R = sumsMod(vector<long long>(a.begin() + n / 2, a.end()), m);
    sort(R.begin(), R.end());
    long long best = 0;
    for (long long v : L) {
        auto it = upper_bound(R.begin(), R.end(), m - 1 - v);   // first b that is too big
        best = max(best, v + *prev(it));   // largest b with v + b < m; b = 0 always fits
    }
    cout << best << '\n';
}
```

## Common mistakes
- Using it when $n$ is small enough for plain $2^n$, or so large that $2^{n/2}$ is still too much ($n > 50$).
- Counting pairs with a hash map of $2^{20}$ entries: slower than sorting, and risky with hacks.
- Overflow: sums of $40$ values up to $10^9$ need `long long`.
- Forgetting to multiply the counts of equal values in the two-pointer combine.

## Problems
- [Meet in the Middle](https://cses.fi/problemset/task/1628) Medium
- [Maximum Subsequence](https://codeforces.com/problemset/problem/888/E) Medium
- [Apple Division](https://cses.fi/problemset/task/1623) Easy
