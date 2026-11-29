#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 3 : rnd(2, 3);                // several cases: stale data from the last one shows up
    cout << T << '\n';
    while (T--) {
        int n = big ? 300 : rnd(1, 5), m = big ? (atoi(argv[1]) % 2 ? 4096 : 4096 - (int)rnd(1, 200)) : rnd(1, 10), q = big ? 20000 : rnd(1, 6);
        int per1000 = big ? (int)rnd(960, 995) : (int)rnd(0, 2) * 400 + 100;   // big: dense rows, so ANDs stay non-empty
        cout << n << ' ' << m << ' ' << q << '\n';
        string s(m, '0');
        for (int i = 0; i < n; i++) {
            for (char& c : s) c = rnd(1, 1000) <= per1000 ? '1' : '0';
            cout << s << '\n';
        }
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 1);
        long long left = 200000;
        for (int k = 0; k < q; k++) {
            int hi = (int)min<long long>({(long long)n, big ? 19LL : n, left - (q - k - 1)});
            int t = rnd(1, hi);
            left -= t;
            shuf(idx);
            cout << t;
            for (int i = 0; i < t; i++) cout << ' ' << idx[i];
            cout << '\n';
        }
    }
}
