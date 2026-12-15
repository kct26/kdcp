---
title: KMP & String Hashing
summary: Find a pattern in a text in linear time, and compare any two substrings in O(1).
---

Checking a pattern at every position of a text is $O(nm)$. The **prefix function** (used by the KMP algorithm) finds all occurrences in $O(n + m)$ by never re-reading text it has matched. **String hashing** turns each substring into a number, so two substrings can be compared in $O(1)$ after an $O(n)$ preparation.

## How it works

A **border** of a string is a proper prefix that is also a suffix: "aba" is a border of "abacaba". The prefix function $\pi[i]$ is the length of the longest border of the first $i + 1$ characters.

```array
index 0
s: a b a c a b a
π: 0 0 1 0 1 2 3
hl 1:6
cap $\pi[6] = 3$: the prefix "abacaba" begins and ends with "aba".
```

To compute $\pi[i]$, try to extend the previous border $j = \pi[i - 1]$ by one character. If $s_i \ne s_j$, fall back to the next shorter border, $j = \pi[j - 1]$, and try again. $j$ grows by at most one per step, so all the falling back is $O(n)$ in total.

## Steps

### Prefix function
**Complexity:** $O(n)$.

```cpp
string s = "abacaba";
int n = s.size();
vector<int> pi(n, 0);
for (int i = 1; i < n; i++) {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];   // fall back to a shorter border
    if (s[i] == s[j]) j++;
    pi[i] = j;
}
for (int x : pi) cout << x << ' ';   // 0 0 1 0 1 2 3
```

### Find a pattern
Compute the prefix function of `p + '#' + t`, where `#` appears in neither string. A position where $\pi = |p|$ is the end of an occurrence of $p$ in $t$. **Complexity:** $O(n + m)$.

### Rolling hash
Treat a string as a number in base $b$ modulo a big prime $M$: $h = s_0 b^{k-1} + s_1 b^{k-2} + \cdots + s_{k-1}$. With prefix hashes $H$ and powers $P$, the hash of $s[l, r)$ is $H[r] - H[l] \cdot P[r - l]$. Equal strings have equal hashes; different strings collide only with tiny probability if $M \approx 2^{61}$ and $b$ is random. **Complexity:** $O(n)$ preparation, $O(1)$ per substring.

```cpp
const unsigned long long MOD = (1ULL << 61) - 1;
auto mul = [&](unsigned long long a, unsigned long long b) { return (unsigned long long)((__uint128_t)a * b % MOD); };
string s = "abcabcab";
int n = s.size();
unsigned long long base = 131;   // in a contest, pick a random base
vector<unsigned long long> H(n + 1, 0), P(n + 1, 1);
for (int i = 0; i < n; i++) {
    H[i + 1] = (mul(H[i], base) + s[i]) % MOD;
    P[i + 1] = mul(P[i], base);
}
auto get = [&](int l, int r) { return (H[r] + MOD - mul(H[l], P[r - l])) % MOD; };   // s[l, r)
cout << (get(0, 3) == get(3, 6)) << (get(0, 3) == get(1, 4)) << '\n';   // 10: "abc" = "abc", "abc" != "bca"
```

## Example: String Matching
**Problem.** Count the occurrences of a pattern $p$ in a text $t$ (both up to $10^6$ characters).

**Idea.** Prefix function of `p + '#' + t`; count the positions with $\pi = |p|$. Because of the `#`, no border can be longer than $|p|$. $O(|p| + |t|)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string t, p;
    cin >> t >> p;
    string s = p + '#' + t;
    int n = s.size(), m = p.size(), count = 0;
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
        if (j == m) count++;
    }
    cout << count << '\n';
}
```

## Example: Password
**Problem.** Find the longest substring of $s$ that is a prefix of $s$, a suffix of $s$, and also appears somewhere in the middle (neither at the start nor at the end). Print it, or "Just a legend".

**Idea.** The candidates are the borders of $s$: $\pi[n-1]$, then $\pi[\pi[n-1] - 1]$, and so on. A border of length $L$ also appears in the middle exactly when some $\pi[i] \ge L$ for $i < n - 1$. So let $L = \pi[n-1]$: if some earlier $\pi[i]$ is at least $L$, answer $L$; otherwise try the next shorter border $\pi[L - 1]$, which always appears inside the longer border, so it is in the middle. $O(n)$.

```array
index 0
s: f i x p r e f i x s u f f i x
π: 0 0 0 0 0 0 1 2 3 0 0 1 1 2 3
hl 1:8
cap The border "fix" of length $3$ also ends at position $8$, in the middle: the answer is "fix".
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    int L = pi[n - 1];
    bool inMiddle = false;
    for (int i = 0; i < n - 1; i++)
        if (pi[i] >= L) inMiddle = true;
    if (L > 0 && !inMiddle) L = pi[L - 1];   // the next border is inside the longer one
    if (L == 0) cout << "Just a legend\n";
    else cout << s.substr(0, L) << '\n';
}
```

## Common mistakes
- Forgetting the separator `#`, so a match can run across the pattern and the text.
- Hashing modulo $2^{64}$ by plain overflow: there are known strings (Thue-Morse) that break it. Use a big prime like $2^{61} - 1$.
- A fixed, well-known base on Codeforces, where solutions can be hacked; choose it randomly.
- `H[r] - H[l] * P[r - l]` without adding `MOD` back, giving negative numbers.

## Problems
- [String Matching](https://cses.fi/problemset/task/1753) Easy
- [Finding Borders](https://cses.fi/problemset/task/1732) Easy
- [Finding Periods](https://cses.fi/problemset/task/1733) Medium
- [Password](https://codeforces.com/problemset/problem/126/B) Medium
- [Compress Words](https://codeforces.com/problemset/problem/1200/E) Medium
- [String Matching](https://open.kattis.com/problems/stringmatching) Easy
