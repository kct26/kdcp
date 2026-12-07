#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 3 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 100000 : rnd(1, 8);
        int shape = big ? (atoi(argv[1]) + T) % 3 : rnd(0, 2);   // big: three cases, one of each shape
        int bits = big ? 30 : 4;
        vector<long long> a(n);
        if (shape == 0) {                       // all bits set everywhere: the largest possible sum
            long long v = big ? (1LL << 30) - 1 : rnd(0, 15);
            for (auto& x : a) x = v;
        } else if (shape == 1) {                // dense: each bit set with probability 9/10
            for (auto& x : a) {
                x = 0;
                for (int b = 0; b < bits; b++) if (rnd(1, 10) <= 9) x |= 1LL << b;
            }
        } else {                                // uniform random values
            for (auto& x : a) x = rnd(0, (1LL << bits) - 1);
        }
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
