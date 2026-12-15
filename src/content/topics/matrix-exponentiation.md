---
title: DP with Matrix Exponentiation
summary: Run a linear recurrence for a huge number of steps in O(k³ log n).
---

Some DPs move from one step to the next with the same **linear** rule, like $F_n = F_{n-1} + F_{n-2}$. If $n$ is $10^{18}$, even $O(n)$ is too slow. Write one step as multiplying a vector by a fixed $k \times k$ matrix $M$; then $n$ steps are multiplying by $M^n$, and fast power computes $M^n$ with only $O(\log n)$ matrix multiplications.

## How it works

For Fibonacci, the pair $(F_{n+1}, F_n)$ is computed from $(F_n, F_{n-1})$ by

$$
\begin{pmatrix} F_{n+1} \\ F_n \end{pmatrix} = \begin{pmatrix} 1 & 1 \\ 1 & 0 \end{pmatrix} \begin{pmatrix} F_n \\ F_{n-1} \end{pmatrix},
\qquad\text{so}\qquad
\begin{pmatrix} F_{n+1} \\ F_n \end{pmatrix} = \begin{pmatrix} 1 & 1 \\ 1 & 0 \end{pmatrix}^{n} \begin{pmatrix} 1 \\ 0 \end{pmatrix}.
$$

Fast power works for matrices just like for numbers, because matrix multiplication is associative: square the matrix, and multiply it into the result when the current bit of $n$ is $1$.

## Steps

### Write one step as a matrix
Put everything the next step needs into a vector (the last $k$ values of the recurrence). Row $i$ of $M$ says how the new value $i$ is made from the old values.

### Multiply matrices
$(AB)_{ij} = \sum_t A_{it} B_{tj}$, taken modulo $p$ when the problem asks. **Complexity:** $O(k^3)$.

### Fast power
**Complexity:** $O(k^3 \log n)$.

```cpp
using Mat = vector<vector<long long>>;
auto mul = [](const Mat& A, const Mat& B) {
    int k = A.size();
    Mat C(k, vector<long long>(k, 0));
    for (int i = 0; i < k; i++)
        for (int t = 0; t < k; t++)
            for (int j = 0; j < k; j++) C[i][j] += A[i][t] * B[t][j];
    return C;
};
auto power = [&](Mat M, long long e) {
    int k = M.size();
    Mat R(k, vector<long long>(k, 0));
    for (int i = 0; i < k; i++) R[i][i] = 1;   // identity
    for (; e > 0; e >>= 1, M = mul(M, M))
        if (e & 1) R = mul(R, M);
    return R;
};
Mat F = {{1, 1}, {1, 0}};
cout << power(F, 10)[0][1] << ' ' << power(F, 50)[0][1] << '\n';   // 55 12586269025
```

### Paths of length k in a graph
If $A$ is the adjacency matrix, $(A^k)_{uv}$ is the number of walks with exactly $k$ edges from $u$ to $v$: a walk of length $k$ is a walk of length $k - 1$ followed by one edge. **Complexity:** $O(n^3 \log k)$.

```graph
node 1@0,0 2@1,0 3@0.5,1
edge 1>2 2>3 3>1 2>1
hl 1>2 2>3
cap The only walk with $2$ edges from $1$ to $3$ is $1 \to 2 \to 3$, so $(A^2)_{13} = 1$.
```

## Example: Fibonacci Numbers
**Problem.** Print $F_n$ modulo $10^9 + 7$ for $n \le 10^{18}$.

**Idea.** Raise the $2 \times 2$ matrix to the power $n$ modulo $10^9 + 7$; the top-right entry is $F_n$. $O(8 \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
using Mat = array<array<long long, 2>, 2>;

Mat mul(const Mat& A, const Mat& B) {
    Mat C{};
    for (int i = 0; i < 2; i++)
        for (int t = 0; t < 2; t++)
            for (int j = 0; j < 2; j++) C[i][j] = (C[i][j] + A[i][t] * B[t][j]) % MOD;
    return C;
}

int main() {
    long long n;
    cin >> n;
    Mat R = {{{1, 0}, {0, 1}}}, M = {{{1, 1}, {1, 0}}};
    for (; n > 0; n >>= 1, M = mul(M, M))
        if (n & 1) R = mul(R, M);
    cout << R[0][1] << '\n';
}
```

## Example: Throwing Dice
**Problem.** Count the ways to get the sum $n$ ($n \le 10^{18}$) by throwing a die any number of times (order matters), modulo $10^9 + 7$.

**Idea.** $dp[n] = dp[n-1] + \cdots + dp[n-6]$ with $dp[0] = 1$. Keep the vector $(dp[n], dp[n-1], \ldots, dp[n-5])$: the first row of $M$ is all ones (the sum), and the other rows shift the values down by one. Then $dp[n]$ is the top-left entry of $M^n$, because the start vector is $(1, 0, 0, 0, 0, 0)$. $O(6^3 \log n)$.

```array
M: 1 1 1 1 1 1
1 0 0 0 0 0
0 1 0 0 0 0
0 0 1 0 0 0
0 0 0 1 0 0
0 0 0 0 1 0
hl 0:0 0:1 0:2 0:3 0:4 0:5
cap The first row adds the last six values; the other rows move each value one place down.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
using Mat = vector<vector<long long>>;

Mat mul(const Mat& A, const Mat& B) {
    int k = A.size();
    Mat C(k, vector<long long>(k, 0));
    for (int i = 0; i < k; i++)
        for (int t = 0; t < k; t++)
            for (int j = 0; j < k; j++) C[i][j] = (C[i][j] + A[i][t] * B[t][j]) % MOD;
    return C;
}

int main() {
    long long n;
    cin >> n;
    Mat M(6, vector<long long>(6, 0)), R(6, vector<long long>(6, 0));
    for (int j = 0; j < 6; j++) M[0][j] = 1;
    for (int i = 1; i < 6; i++) M[i][i - 1] = 1;
    for (int i = 0; i < 6; i++) R[i][i] = 1;
    for (; n > 0; n >>= 1, M = mul(M, M))
        if (n & 1) R = mul(R, M);
    cout << R[0][0] << '\n';
}
```

## Common mistakes
- Multiplying in the wrong order: matrix products are not commutative (powers of the same matrix are, but mixing matrices is not).
- Overflow in `A[i][t] * B[t][j]`: both are below $10^9 + 7$, so the product fits in `long long`, but adding many of them without `% MOD` does not.
- Starting the power with a zero matrix instead of the identity.
- Using it for $k = 200$ and $\log n = 60$: $200^3 \cdot 60 \approx 5 \cdot 10^8$, too slow in most limits.

## Problems
- [Fibonacci Numbers](https://cses.fi/problemset/task/1722) Easy
- [Throwing Dice](https://cses.fi/problemset/task/1096) Medium
- [Graph Paths I](https://cses.fi/problemset/task/1723) Medium
- [Walk](https://atcoder.jp/contests/dp/tasks/dp_r) Medium
- [Graph Paths II](https://cses.fi/problemset/task/1724) Hard
- [Plant](https://codeforces.com/problemset/problem/185/A) Easy
