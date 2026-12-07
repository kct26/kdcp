#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: all zeros and k = 0 (answer about n²/2), 1: tiny values, 2: wide values
        long long lim = shape == 0 ? 0 : shape == 1 ? 3 : (big ? (1LL << 30) - 1 : 7);
        vector<long long> a(n);
        for (auto& x : a) x = rnd(0, lim);
        long long k = 0;
        if (shape == 1) k = rnd(0, lim);
        if (shape == 2) {                       // k = XOR of a random segment, so it has matches
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            for (int i = l; i <= r; i++) k ^= a[i];
        }
        cout << n << ' ' << k << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
