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
        // 0: random wide values, 1: few distinct values (many equal ends), 2: nearly decreasing
        cout << n << '\n';
        for (int i = 0; i < n; i++) {
            long long x = shape == 0 ? rnd(-1000000, 1000000) : shape == 1 ? rnd(-2, 2) : 1000000 - 10LL * i * (big ? 1 : 100000) / (big ? 1 : 100000) + rnd(-15, 15);
            x = max(-1000000LL, min(1000000LL, x));
            cout << x << " \n"[i + 1 == n];
        }
    }
}
