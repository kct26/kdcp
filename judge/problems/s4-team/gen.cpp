#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 30;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 8);
        int shape = big ? (atoi(argv[1]) % 2 ? 2 : 0) : rnd(0, 2);   // big: k = n or a random k, both overflow an int sum
        int k = shape == 0 ? n : (shape == 1 ? (int)rnd(1, min(n, 3)) : (int)rnd(1, n));   // k = n gives the most negative answers
        long long amax = big ? 1000000000 : 10, bmax = big ? 1000000000 : (rnd(0, 1) ? 3 : 10);
        cout << n << ' ' << k << '\n';
        for (int i = 0; i < n; i++) cout << rnd(0, amax) << ' ' << rnd(0, bmax) << '\n';
    }
}
