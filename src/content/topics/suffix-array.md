---
title: Suffix Array
summary: Sort all suffixes of a string; with the LCP array it answers many substring questions.
---

The **suffix array** of a string lists the starting positions of all its suffixes in sorted order. Every substring is the start of some suffix, so sorting suffixes puts equal substrings next to each other. Together with the **LCP array** (how many first letters neighbouring suffixes share), it counts distinct substrings, finds repeated substrings and searches for patterns.

## How it works

For "banana" the suffixes in sorted order are:

| $i$ | `sa[i]` | suffix | `lcp[i]` with the next one |
| --- | --- | --- | --- |
| 0 | 5 | a | 1 |
| 1 | 3 | ana | 3 |
| 2 | 1 | anana | 0 |
| 3 | 0 | banana | 0 |
| 4 | 4 | na | 2 |
| 5 | 2 | nana | — |

Suffixes that start with the same letters are neighbours: "ana" and "anana" share $3$ letters, so "ana" appears twice in the string.

Sorting the suffixes directly costs $O(n^2 \log n)$. **Prefix doubling** is faster: first sort by the first letter, then by the first $2$, $4$, $8$, … letters. A suffix's first $2k$ letters are its first $k$ letters followed by the first $k$ letters of the suffix $k$ positions later, so sorting by $2k$ letters means sorting pairs of ranks from the previous round.

## Steps

### Prefix doubling
Give each suffix a rank by its first letter. In each round, sort by the pair (rank of $i$, rank of $i + k$), then give new ranks (equal pairs get equal ranks). Stop when all ranks differ. Appending a character smaller than all letters (`$`) makes comparisons simple. **Complexity:** $O(n \log^2 n)$ with `sort`.

### LCP with Kasai's algorithm
Go through the suffixes in order of their **position** in the string. If the suffix at $i$ shares $h$ letters with its neighbour in the sorted order, the suffix at $i + 1$ shares at least $h - 1$ with its own neighbour, so $h$ only drops by one per step. **Complexity:** $O(n)$.

```cpp
string s = "banana";
string t = s + '$';
int n = t.size();
vector<int> sa(n), rk(n), tmp(n);
iota(sa.begin(), sa.end(), 0);
for (int i = 0; i < n; i++) rk[i] = t[i];
for (int k = 1;; k <<= 1) {
    auto cmp = [&](int a, int b) {
        if (rk[a] != rk[b]) return rk[a] < rk[b];
        return rk[(a + k) % n] < rk[(b + k) % n];
    };
    sort(sa.begin(), sa.end(), cmp);
    tmp[sa[0]] = 0;
    for (int i = 1; i < n; i++) tmp[sa[i]] = tmp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
    rk = tmp;
    if (rk[sa[n - 1]] == n - 1) break;   // all ranks are different
}
sa.erase(sa.begin());   // drop the suffix "$"
n--;
for (int i = 0; i < n; i++) rk[sa[i]] = i;
vector<int> lcp(n - 1, 0);
for (int i = 0, h = 0; i < n; i++) {
    if (rk[i] == n - 1) { h = 0; continue; }
    int j = sa[rk[i] + 1];
    while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
    lcp[rk[i]] = h;
    if (h > 0) h--;
}
for (int x : sa) cout << x << ' ';     // 5 3 1 0 4 2
cout << '\n';
for (int x : lcp) cout << x << ' ';    // 1 3 0 0 2
```

### Search for a pattern
All suffixes that start with a pattern $p$ form one block of the suffix array. Find its ends with two binary searches, comparing $p$ with the first $|p|$ letters of a suffix. **Complexity:** $O(|p| \log n)$.

## Example: Distinct Substrings
**Problem.** Count the distinct substrings of a string of length $n \le 10^5$.

**Idea.** Every substring is a prefix of some suffix. The suffix at `sa[i]` has $n - sa[i]$ prefixes, and the first `lcp[i - 1]` of them already appeared as prefixes of the previous suffix. So the answer is $\dfrac{n(n+1)}{2}$ minus the sum of the LCP array. For "banana": $21 - 6 = 15$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string t = s + '$';
    int n = t.size();
    vector<int> sa(n), rk(n), tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; i++) rk[i] = t[i];
    for (int k = 1;; k <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rk[a] != rk[b]) return rk[a] < rk[b];
            return rk[(a + k) % n] < rk[(b + k) % n];
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) tmp[sa[i]] = tmp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
        rk = tmp;
        if (rk[sa[n - 1]] == n - 1) break;
    }
    sa.erase(sa.begin());
    n--;
    for (int i = 0; i < n; i++) rk[sa[i]] = i;
    long long answer = 1LL * n * (n + 1) / 2;
    for (int i = 0, h = 0; i < n; i++) {
        if (rk[i] == n - 1) { h = 0; continue; }
        int j = sa[rk[i] + 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        answer -= h;   // lcp of this suffix and the next one
        if (h > 0) h--;
    }
    cout << answer << '\n';
}
```

## Example: Repeating Substring
**Problem.** Find the longest substring that occurs at least twice in a string (occurrences may overlap), or print $-1$.

**Idea.** A substring that occurs twice is a common prefix of two suffixes, and the longest common prefix of any two suffixes is reached by two **neighbours** in the suffix array. So the answer is the largest `lcp[i]`, and the substring starts at `sa[i]`.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    string t = s + '$';
    int n = t.size();
    vector<int> sa(n), rk(n), tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int i = 0; i < n; i++) rk[i] = t[i];
    for (int k = 1;; k <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rk[a] != rk[b]) return rk[a] < rk[b];
            return rk[(a + k) % n] < rk[(b + k) % n];
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) tmp[sa[i]] = tmp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
        rk = tmp;
        if (rk[sa[n - 1]] == n - 1) break;
    }
    sa.erase(sa.begin());
    n--;
    for (int i = 0; i < n; i++) rk[sa[i]] = i;
    int bestLen = 0, bestStart = 0;
    for (int i = 0, h = 0; i < n; i++) {
        if (rk[i] == n - 1) { h = 0; continue; }
        int j = sa[rk[i] + 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        if (h > bestLen) bestLen = h, bestStart = i;
        if (h > 0) h--;
    }
    if (bestLen == 0) cout << -1 << '\n';
    else cout << s.substr(bestStart, bestLen) << '\n';
}
```

## Common mistakes
- Forgetting the sentinel `$`, so comparisons wrap around into the start of the string.
- Comparing suffixes letter by letter while sorting: $O(n^2 \log n)$, too slow.
- Off-by-one between `lcp[i]` (suffix $i$ and $i + 1$ in sorted order) and the original positions.
- Resetting $h$ to $0$ at every step of Kasai, which makes it $O(n^2)$.

## Problems
- [Suffix Sorting](https://open.kattis.com/problems/suffixsorting) Easy
- [Distinct Substrings](https://cses.fi/problemset/task/2105) Medium
- [Repeating Substring](https://cses.fi/problemset/task/2106) Medium
- [String Matching](https://cses.fi/problemset/task/1753) Easy
