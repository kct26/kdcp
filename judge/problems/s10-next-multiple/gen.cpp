#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 100000 : rnd(1, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 3);
        // 0: large values that are almost never multiples of each other (most answers -1, far scans),
        // 1: many 1s and small values (looping over multiples of a[i] is too slow),
        // 2: random, 3 (small only): tiny values with many repeats
        vector<int> a(n);
        if (shape == 0) {
            for (int& x : a) x = big ? rnd(50001, 100000) : rnd(6, 11);
            if (big) for (int t = 0; t < 50; t++) a[rnd(n / 2, n - 1)] = 2 * a[rnd(0, n / 2)] <= 100000 ? 2 * a[rnd(0, n / 2)] : 100000;
        } else if (shape == 1) {
            for (int& x : a) x = rnd(0, 3) ? (int)rnd(1, 3) : (int)rnd(1, big ? 100000 : 30);
        } else if (shape == 2) {
            for (int& x : a) x = rnd(1, big ? 100000 : 30);
        } else {
            for (int& x : a) x = rnd(1, 6);
        }
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
