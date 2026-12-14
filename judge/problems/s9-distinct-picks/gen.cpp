#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 7);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: built around a permutation with narrow segments (YES), 1: wide segments (YES),
        // 2: like 0 but two segments squeezed onto the same single number (NO); small tests may be random
        int width = shape == 1 ? n : (big ? 3 : 2);
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        shuf(p);
        vector<pair<int, int>> seg(n);
        for (int i = 0; i < n; i++) seg[i] = {max(1LL, p[i] - rnd(0, width)), min((long long)n, p[i] + rnd(0, width))};
        if (shape == 2 && n >= 2) {
            int x = rnd(1, n);
            seg[0] = {x, x};
            seg[1] = {x, x};
        }
        if (!big && rnd(0, 2) == 0)
            for (auto& s : seg) { int l = rnd(1, n); s = {l, (int)rnd(l, n)}; }
        shuf(seg);
        cout << n << '\n';
        for (auto [l, r] : seg) cout << l << ' ' << r << '\n';
    }
}
