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
        int n = big ? 200000 : rnd(2, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        vector<long long> a(n);
        if (shape == 0) {                       // random values: answer usually > 0
            for (auto& x : a) x = rnd(0, big ? (1LL << 30) - 1 : 31);
        } else if (shape == 1) {                // narrow range: duplicates likely, answer often 0
            for (auto& x : a) x = rnd(0, big ? 100000 : 3);
        } else {                                // two far-apart clusters
            for (auto& x : a) {
                long long hi = rnd(0, 1) << (big ? 29 : 4);
                x = hi | rnd(0, big ? (1LL << 20) - 1 : 7);
            }
        }
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
