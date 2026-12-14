#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int total = big ? 200000 : rnd(2, 9);
        int n = big ? rnd(1, total - 1) : rnd(1, total - 1), m = total - n;
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: random wide values, 1: few distinct values (many ties), 2: every a below every b, or above
        long long lo = shape == 1 ? -2 : -1000000000, hi = shape == 1 ? 2 : 1000000000;
        vector<long long> a(n), b(m);
        for (auto& x : a) x = rnd(lo, hi);
        for (auto& x : b) x = rnd(lo, hi);
        if (shape == 2) {
            for (auto& x : a) x = rnd(-1000000000, -1);
            for (auto& x : b) x = rnd(0, 1000000000);
            if (rnd(0, 1)) swap(a, b), swap(n, m);
        }
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        cout << n << ' ' << m << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
        for (int i = 0; i < m; i++) cout << b[i] << " \n"[i + 1 == m];
    }
}
