#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
// Plain modulo and our own shuffle: their results are fixed by the seed alone, so the
// tests come out identical on every compiler and platform (the standard helpers do not).
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
template <class V> void shuf(V& v) { for (int i = (int)v.size() - 1; i > 0; i--) swap(v[i], v[rnd(0, i)]); }
void print(vector<int> d) {
    shuf(d);
    cout << d.size();
    for (int x : d) cout << ' ' << x;
    cout << '\n';
}
vector<int> pick(int D, int k) {                // k distinct days from 1..D
    vector<int> all(D);
    iota(all.begin(), all.end(), 1);
    shuf(all);
    return vector<int>(all.begin(), all.begin() + k);
}
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 5000 : rnd(2, 6);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        int D = big || shape == 0 ? 30 : rnd(1, 8);     // few days: many overlaps
        cout << n << '\n';
        if (shape == 2) {
            // sparse workers, plus one planted pair that shares many days
            int a = rnd(0, n - 1), b = rnd(0, n - 2); if (b >= a) b++;
            vector<int> common = pick(D, big ? 14 : rnd(1, D));
            for (int i = 0; i < n; i++) {
                if (i == a || i == b) print(common);
                else print(pick(D, rnd(0, big ? 9 : D)));
            }
        } else {
            for (int i = 0; i < n; i++) print(pick(D, shape == 1 && big ? rnd(27, 30) : rnd(0, D)));
        }
    }
}
