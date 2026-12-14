#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 30 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 100000 : rnd(1, 6);
        int shape = rnd(0, 2);
        // 0: all negative, 1: all positive, 2: anything
        long long lo = shape == 1 ? 1 : -1000000000, hi = shape == 0 ? -1 : 1000000000;
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << rnd(lo, hi) << " \n"[i + 1 == n];
    }
}
