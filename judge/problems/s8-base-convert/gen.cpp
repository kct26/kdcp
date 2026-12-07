#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 10 : rnd(1, 3);
    cout << T << '\n';
    while (T--) {
        int q = big ? 10000 : rnd(1, 8);
        cout << q << '\n';
        for (int k = 0; k < q; k++) {
            if (rnd(0, 1)) {
                int len = rnd(0, 1) ? 60 : (int)rnd(1, 60);
                int zeros = rnd(0, 3) == 0 ? (int)rnd(0, len) : 0;     // leading zeros, sometimes all of them
                string s(len, '0');
                for (int i = zeros; i < len; i++) s[i] = char('0' + rnd(0, 1));
                if (zeros < len && rnd(0, 1)) s[zeros] = '1';
                cout << "1 " << s << '\n';
            } else {
                int w = rnd(0, 4) == 0 ? 0 : (rnd(0, 1) ? 60 : (int)rnd(1, 60));   // bit width of x
                long long x = w == 0 ? 0 : (long long)(rng() >> (64 - w));
                cout << "2 " << x << '\n';
            }
        }
    }
}
