#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 7);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 3);
        // 0: S about half the total (long windows), 1: S above the total (-1),
        // 2: S small, 3 (small only): coordinates from a tiny range, so villages share points
        long long xmax = shape == 3 ? 3 : (big ? 1000000000 : 20);
        long long amax = big ? 1000000000 : 6;
        vector<pair<long long, long long>> v(n);
        long long total = 0;
        for (auto& [x, a] : v) { x = rnd(0, xmax); a = rnd(1, amax); total += a; }
        long long S = shape == 0 ? total / 2 + 1 : shape == 1 ? total + rnd(1, 5) : rnd(1, max(1LL, total / (big ? 1000 : 2)));
        if (shape == 3) S = rnd(1, total);
        cout << n << ' ' << S << '\n';
        for (auto [x, a] : v) cout << x << ' ' << a << '\n';
    }
}
