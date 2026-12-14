#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: small k, 1: k about n/2, 2: few distinct values (ties)
        int k = shape == 1 ? rnd(max(1, n / 2), n) : rnd(1, max(1, big ? 50 : n));
        long long lim = shape == 2 ? 3 : 1000000000;
        cout << n << ' ' << k << '\n';
        for (int i = 0; i < n; i++) cout << rnd(-lim, lim) << " \n"[i + 1 == n];
    }
}
