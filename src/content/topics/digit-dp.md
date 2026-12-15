---
title: Digit DP
summary: Count the numbers from L to R whose digits have some property.
---

**Digit DP** counts numbers in a huge range, like $[1, 10^{18}]$ or even numbers with $10^4$ digits, whose digits satisfy a condition: the digit sum is divisible by $D$, no two neighbouring digits are equal, and so on. It builds the number digit by digit from the left and only remembers what the condition needs, so the work depends on the **number of digits**, not on the size of the numbers.

## How it works

Count $f(N)$ = how many numbers in $[0, N]$ are good; then the answer for $[L, R]$ is $f(R) - f(L - 1)$. While writing digits from the left, the number so far is either still **tight** (equal to the prefix of $N$, so the next digit can be at most the next digit of $N$) or already smaller (every digit $0$ to $9$ is allowed from now on).

```tree
("N = 325" ("0..2 _ _ free") ("3 _ _ tight" ("30..31 _ free") ("32 _ tight" ("320..324 free") ("325 tight"))))
hl "3 _ _ tight" "32 _ tight" "325 tight"
cap Counting up to $325$: once a digit is smaller than $N$'s digit, the rest is free (any digits). Only one path stays tight all the way.
```

## Steps

### Count up to N
Write $N$ as a digit string. The answer for a range is $f(R) - f(L - 1)$; take care with $L = 0$.

### State
`dp[pos][state][tight]`: how many ways to fill the digits from `pos` onwards, where `state` is what the condition needs (digit sum modulo $D$, the previous digit, …). Usually written as a memoized recursion; only states with `tight = false` need to be memoized, since tight states form a single path. **Complexity:** digits $\times$ states $\times$ $10$.

```cpp
// how many numbers in [0, N] have digit sum S? (checked against brute force)
string N = "325";
int S = 10;
int L = N.size();
vector<vector<long long>> memo(L, vector<long long>(S + 1, -1));
function<long long(int, int, bool)> go = [&](int pos, int sum, bool tight) -> long long {
    if (sum > S) return 0;
    if (pos == L) return sum == S;
    if (!tight && memo[pos][sum] != -1) return memo[pos][sum];
    long long res = 0;
    int limit = tight ? N[pos] - '0' : 9;
    for (int d = 0; d <= limit; d++) res += go(pos + 1, sum + d, tight && d == limit);
    if (!tight) memo[pos][sum] = res;
    return res;
};
int brute = 0;
for (int x = 0; x <= 325; x++) {
    int s = 0;
    for (int y = x; y > 0; y /= 10) s += y % 10;
    brute += (s == S);
}
cout << go(0, 0, true) << ' ' << brute << '\n';   // 31 31
```

### Leading zeros
Short numbers are written with leading zeros (`007`). That is harmless for digit sums, but wrong for conditions on neighbouring digits: add a flag `started` that stays false while only zeros were written.

## Example: Digit Sum
**Problem.** Count the integers from $1$ to $K$ ($K < 10^{10000}$) whose digit sum is a multiple of $D \le 100$, modulo $10^9 + 7$.

**Idea.** The state is the digit sum modulo $D$. Go through the digits of $K$ from the left with an array `dp[r]` for the free numbers (already smaller than $K$) and one tight path. In the end, `dp[0]` plus the tight path (if $K$ itself is good) counts $[0, K]$; subtract $1$ for the number $0$. $O(|K| \cdot D \cdot 10)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    string K;
    int D;
    cin >> K >> D;
    vector<long long> dp(D, 0);   // free numbers by digit sum mod D
    int tightSum = 0;             // digit sum of the tight prefix, mod D
    for (char ch : K) {
        int k = ch - '0';
        vector<long long> nd(D, 0);
        for (int r = 0; r < D; r++)
            if (dp[r])
                for (int d = 0; d <= 9; d++) nd[(r + d) % D] = (nd[(r + d) % D] + dp[r]) % MOD;
        for (int d = 0; d < k; d++) nd[(tightSum + d) % D] = (nd[(tightSum + d) % D] + 1) % MOD;   // leave the tight path
        tightSum = (tightSum + k) % D;
        dp = nd;
    }
    long long answer = (dp[0] + (tightSum == 0) - 1 + MOD) % MOD;   // add K itself, remove 0
    cout << answer << '\n';
}
```

## Example: Counting Numbers
**Problem.** Count the integers in $[a, b]$ ($0 \le a \le b \le 10^{18}$) in which no two neighbouring digits are equal.

**Idea.** $f(x)$ counts $[0, x]$ with state (position, previous digit, tight, started). While the number has not started, a $0$ is a leading zero and does not count as the previous digit. The answer is $f(b) - f(a - 1)$, with $f(-1) = 0$.

```cpp
#include <bits/stdc++.h>
using namespace std;

string N;
long long memo[20][11][2];

long long go(int pos, int prev, bool tight, bool started) {   // prev = 10: none yet
    if (pos == (int)N.size()) return 1;
    long long& m = memo[pos][prev][started];
    if (!tight && m != -1) return m;
    long long res = 0;
    int limit = tight ? N[pos] - '0' : 9;
    for (int d = 0; d <= limit; d++) {
        if (started && d == prev) continue;   // two equal neighbours
        bool nowStarted = started || d != 0;
        res += go(pos + 1, nowStarted ? d : 10, tight && d == limit, nowStarted);
    }
    if (!tight) m = res;
    return res;
}

long long f(long long x) {   // numbers in [0, x]
    if (x < 0) return 0;
    N = to_string(x);
    memset(memo, -1, sizeof memo);
    return go(0, 10, true, false);
}

int main() {
    long long a, b;
    cin >> a >> b;
    cout << f(b) - f(a - 1) << '\n';
}
```

## Common mistakes
- Memoizing tight states, which mixes up different values of $N$'s digits.
- Treating leading zeros as real digits when the condition looks at neighbours or at the count of zeros.
- Forgetting that $f$ counts $0$ too: subtract it when the range starts at $1$.
- Reusing the memo table for a different $N$ without clearing it: `pos` counts from the left, so the same `pos` means a different number of remaining digits.

## Problems
- [Digit Sum](https://atcoder.jp/contests/dp/tasks/dp_s) Easy
- [Counting Numbers](https://cses.fi/problemset/task/2220) Medium
- [Magic Numbers](https://codeforces.com/problemset/problem/628/D) Hard
