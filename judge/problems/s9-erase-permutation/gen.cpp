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
        int n = big ? 200000 : rnd(1, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 3);
        // 0: 1, n, 2, n-1, ... (each operation erases two elements), 1: random,
        // 2: smallest and largest pushed to the two ends, the rest in blocks, 3 (small only): sorted
        vector<int> a(n);
        iota(a.begin(), a.end(), 1);
        if (shape == 0) {
            int l = 1, r = n;
            for (int i = 0; i < n; i++) a[i] = (i % 2 == 0) ? l++ : r--;
            if (big && rnd(0, 1)) reverse(a.begin(), a.end());
        } else if (shape == 1 || shape == 2) {
            shuf(a);
            if (shape == 2) {
                // values near the middle in the middle, small and large ones spread to the sides
                sort(a.begin(), a.end(), [&](int x, int y) { return abs(2 * x - n) > abs(2 * y - n); });
                vector<int> b(n);
                int l = 0, r = n - 1;
                for (int i = 0; i < n; i++) (i % 2 == 0 ? b[l++] : b[r--]) = a[i];
                a = b;
            }
        }
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
