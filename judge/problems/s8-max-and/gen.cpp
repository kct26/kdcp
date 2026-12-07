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
        int bits = big ? 30 : rnd(1, 5);
        long long full = (1LL << bits) - 1;
        vector<long long> a(n);
        int k;
        if (shape == 0) {                       // random values
            for (auto& x : a) x = rnd(0, full);
            k = big ? rnd(2, 50) : rnd(1, n);
        } else if (shape == 1) {                // many values share their high bits
            long long base = rnd(0, full) & ~((1LL << (bits / 2)) - 1);
            for (auto& x : a) x = rnd(0, 3) ? (base | rnd(0, (1LL << (bits / 2)) - 1)) : rnd(0, full);
            k = big ? rnd(1000, 100000) : rnd(1, n);
        } else {                                // k = 1 (the maximum) or k = n (AND of all)
            for (auto& x : a) x = full ^ (rnd(0, 7) ? 0 : (1LL << rnd(0, bits - 1)));
            k = rnd(0, 1) ? 1 : n;
        }
        cout << n << ' ' << k << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
