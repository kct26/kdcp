---
title: Probability
summary: Compute probabilities by counting equally likely outcomes, or with a DP over states.
---

A probability is a number between $0$ and $1$ saying how likely an event is. In contests there are two main ways to compute one: count the outcomes when all of them are equally likely, or run a DP where each state stores the probability of reaching it. The answer is printed as a decimal, or as $P \cdot Q^{-1}$ modulo a prime.

## How it works

When every outcome is equally likely, the probability of an event is the number of outcomes in it divided by the number of all outcomes. When the process happens in steps, follow it step by step: the probability of a path of choices is the **product** of the probabilities along it, and the probability of an event is the **sum** over all paths that lead to it.

```tree
(start ("H 0.3" ("HH 0.18") ("HT 0.12")) ("T 0.7" ("TH 0.42") ("TT 0.28")))
hl "HT 0.12" "TH 0.42"
cap Two coins with heads probabilities $0.3$ and $0.6$. Exactly one head (green) has probability $0.12 + 0.42 = 0.54$.
```

## Steps

### Count equally likely outcomes
List or count the favourable outcomes and divide by the total. Two dice have $36$ equally likely outcomes, and $6$ of them sum to $7$. **Complexity:** the size of the count.

```cpp
int good = 0;
for (int a = 1; a <= 6; a++)
    for (int b = 1; b <= 6; b++) good += (a + b == 7);
cout << fixed << setprecision(6) << good / 36.0 << '\n';   // 0.166667
```

### DP over states
`dp[state]` = the probability of being in that state. Each step moves probability from every state to its next states, multiplied by the chance of each move. **Complexity:** states times moves.

```cpp
// distribution of the sum of 2 dice
vector<double> dp(13, 0);
dp[0] = 1;
for (int t = 0; t < 2; t++) {
    vector<double> nd(13, 0);
    for (int s = 0; s <= 12; s++)
        for (int d = 1; d <= 6 && s + d <= 12; d++) nd[s + d] += dp[s] / 6;
    dp = nd;
}
cout << fixed << setprecision(6) << dp[7] << '\n';   // 0.166667
```

### Probabilities modulo a prime
If the answer must be printed as $P \cdot Q^{-1} \bmod p$, do the whole computation modulo $p$ and replace each division by $q$ with multiplication by $q^{-1} = q^{p-2}$. **Complexity:** $O(\log p)$ per inverse.

```cpp
const long long MOD = 1000000007;
auto power = [&](long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
};
cout << 6 * power(36, MOD - 2) % MOD << '\n';   // 166666668, which is 1/6 modulo p
```

## Example: Coins
**Problem.** $n$ coins ($n$ odd, $n \le 2999$); coin $i$ shows heads with probability $p_i$. Toss all of them. What is the probability of more heads than tails?

**Idea.** `dp[h]` = the probability of exactly $h$ heads among the coins tossed so far. Tossing coin $i$: $h$ heads either stay (tails, $1 - p_i$) or came from $h - 1$ (heads, $p_i$). Update $h$ from high to low so one array is enough. The answer sums `dp[h]` for $h > \dfrac{n}{2}$. $O(n^2)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<double> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        double p;
        cin >> p;
        for (int h = i + 1; h >= 0; h--)
            dp[h] = dp[h] * (1 - p) + (h > 0 ? dp[h - 1] * p : 0);
    }
    double answer = 0;
    for (int h = n / 2 + 1; h <= n; h++) answer += dp[h];
    cout << fixed << setprecision(10) << answer << '\n';
}
```

## Example: Dice Probability
**Problem.** Throw a die $n \le 100$ times. What is the probability that the sum is between $a$ and $b$? Print it with $6$ decimals.

**Idea.** The sum is at most $600$, so `dp[s]` = the probability that the throws so far sum to $s$, updated $n$ times exactly like the two-dice snippet. Then add `dp[s]` for $a \le s \le b$. $O(n \cdot 6n \cdot 6)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b;
    cin >> n >> a >> b;
    int maxSum = 6 * n;
    vector<double> dp(maxSum + 1, 0);
    dp[0] = 1;
    for (int t = 0; t < n; t++) {
        vector<double> nd(maxSum + 1, 0);
        for (int s = 0; s <= maxSum; s++)
            if (dp[s] > 0)
                for (int d = 1; d <= 6 && s + d <= maxSum; d++) nd[s + d] += dp[s] / 6;
        dp = nd;
    }
    double answer = 0;
    for (int s = a; s <= b; s++) answer += dp[s];
    printf("%.6f\n", answer);
}
```

## Common mistakes
- Adding probabilities of events that overlap; only add when the cases cannot happen together.
- Integer division: `good / 36` is $0$; write `good / 36.0`.
- Printing too few digits; use `fixed << setprecision(10)` unless the problem says otherwise.
- Updating a one-array DP in the wrong direction, so a coin is counted twice.

## Problems
- [Coins](https://atcoder.jp/contests/dp/tasks/dp_i) Easy
- [Dice Probability](https://cses.fi/problemset/task/1725) Easy
- [Inversion Probability](https://cses.fi/problemset/task/1728) Medium
- [Bag of mice](https://codeforces.com/problemset/problem/148/D) Medium
- [Ilya and Escalator](https://codeforces.com/problemset/problem/518/D) Medium
