#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 6);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: small values, 1: values up to 1e9, 2: powers of two and their neighbours
        cout << n << '\n';
        for (int i = 0; i < n; i++) {
            long long x = shape == 0 ? rnd(1, 9) : shape == 1 ? rnd(1, 1000000000) : (1LL << rnd(0, 29)) + rnd(-1, 1);
            cout << max(1LL, x) << " \n"[i + 1 == n];
        }
    }
}
