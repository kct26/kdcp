#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    const int V = 200000;
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 7);
        // 0: permutation with elements multiplied by k^t (solvable), 1: same with k = m^2 or m^3, so k = m also works
        // but costs more, 2: solvable then one element changed (usually -1), 3 (small): random, 4 (small): permutation,
        // 5 (small): permutation multiplied with k = 2^j, where a larger power of 2 fits the product but fails,
        // 6 (small): permutation with a factor moved between two elements (product n!, not a permutation),
        // 7 (small): like 0, then one division moved between two elements with the same root (counts match, -1)
        int lim = big ? V : (int)rnd(8, 64);
        vector<int> a(n);
        iota(a.begin(), a.end(), 1);
        long long k = 2;
        if (shape == 0 || shape == 2) k = big ? rnd(2, 12) : rnd(2, 6);
        if (shape == 7) { k = 2; n = rnd(5, 8); a.resize(n); iota(a.begin(), a.end(), 1); }
        if (shape == 1) { long long m = rnd(2, 3); k = rnd(0, 1) ? m * m : m * m * m; }
        if (shape == 5) k = 2;
        if (shape <= 2 || shape == 5 || shape == 7) {
            int moves = big ? n / (int)rnd(2, 8) : rnd(1, n);
            for (int t = 0; t < moves; t++) {
                int i = rnd(0, n - 1);
                while (a[i] * k <= lim && rnd(0, 2)) a[i] *= k;
            }
            if (shape == 2) {
                int i = rnd(0, n - 1);
                a[i] = rnd(1, lim);
            }
            if (shape == 7) {
                auto root = [&](long long x) { while (x % k == 0) x /= k; return x; };
                auto ex = [&](long long x) { int e = 0; while (x % k == 0) x /= k, e++; return e; };
                for (int t = 0; t < 400; t++) {
                    int i = rnd(0, n - 1), j = rnd(0, n - 1);
                    if (i != j && a[i] % k == 0 && root(a[i]) == root(a[j]) && ex(a[j]) >= ex(a[i]) && a[j] * k <= lim) {
                        a[i] /= k, a[j] *= k;
                        break;
                    }
                }
            }
        } else if (shape == 6) {
            for (int t = 0; t < 200; t++) {
                int i = rnd(0, n - 1), j = rnd(0, n - 1), f = rnd(2, 6);
                if (i != j && a[i] % f == 0 && (long long)a[j] * f <= lim) {
                    a[i] /= f, a[j] *= f;
                    break;
                }
            }
        } else if (shape == 3) {
            for (int& x : a) x = rnd(1, lim);
        }
        shuf(a);
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
