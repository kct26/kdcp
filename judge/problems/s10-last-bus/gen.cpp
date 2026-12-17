#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 7);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 3);
        // 0: random values up to 1e9, 1: clusters far apart (where the small bus goes matters),
        // 2: many equal values, 3 (small only): tiny values
        vector<long long> a(n);
        if (shape == 0) {
            for (auto& x : a) x = rnd(1, 1000000000);
        } else if (shape == 1) {
            int c = big ? 2000 : 3;
            for (auto& x : a) x = rnd(0, c - 1) * (1000000000 / c) + rnd(1, big ? 1000 : 3);
        } else if (shape == 2) {
            for (auto& x : a) x = rnd(0, 3) ? 7 : rnd(1, big ? 1000000000 : 20);
        } else {
            for (auto& x : a) x = rnd(1, 9);
        }
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
