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
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: values up to 10^18, 1: tiny values (many repeats), 2: values just under 2^31 and above
        long long lo = shape == 2 ? (1LL << 31) - 50 : 0;
        long long hi = shape == 0 ? 1000000000000000000LL : shape == 1 ? 6 : (1LL << 31) + 50;
        long long odd = rnd(lo, hi);
        vector<long long> a((size_t)(2 * rnd(0, 2) + 1), odd);   // odd appears 1, 3 or 5 times
        int pairs = big ? 99997 : rnd(0, 4);
        for (int p = 0; p < pairs; p++) {
            long long v = rnd(lo, hi);
            while (v == odd) v = rnd(lo, hi);
            a.push_back(v); a.push_back(v);
        }
        shuf(a);
        cout << a.size() << '\n';
        for (size_t i = 0; i < a.size(); i++) cout << a[i] << " \n"[i + 1 == a.size()];
    }
}
