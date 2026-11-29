#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
string bits(int len, int pct) {                 // each character is 1 with probability pct%
    string r(len, '0');
    for (char& c : r) if (rnd(1, 100) <= pct) c = '1';
    return r;
}
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 100000 : rnd(1, 12);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 3);
        string s, t;
        if (shape == 0) {                       // s = 000...01, t = 0...01: every window nearly matches
            int k = big ? n / 2 : rnd(1, n);
            s = string(n, '0'); s[n - 1] = '1';
            if (big) s[rnd(0, n / 4)] = '1';
            t = string(k, '0'); t[k - 1] = '1';
        } else if (shape == 1) {                // periodic: many overlapping matches
            int p = rnd(1, 3), k = big ? n / 2 + rnd(0, 10) : rnd(1, n);
            string unit = bits(p, 50);
            for (int i = 0; i < n; i++) s += unit[i % p];
            if (big) s[rnd(n / 2, n - 1)] ^= 1;
            t = s.substr(rnd(0, n - k), k);
        } else if (shape == 2) {                // random text, pattern cut from it
            s = bits(n, rnd(10, 90));
            int k = big ? rnd(1, 20) : rnd(1, n);
            t = s.substr(rnd(0, n - k), k);
            if (!big && rnd(0, 1)) t[rnd(0, k - 1)] ^= 1;
        } else {                                // fully random
            s = bits(n, 50);
            t = bits(rnd(1, n), 50);
        }
        cout << n << ' ' << t.size() << '\n' << s << '\n' << t << '\n';
    }
}
