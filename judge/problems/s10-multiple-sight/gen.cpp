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
        // 0: random values, 1: values with many divisors (multiples of 840, plus 83160 with 128 divisors),
        // 2: decreasing values with the maximum last (a total far above 2^31), 3 (small only): tiny values with repeats
        vector<int> a(n);
        if (shape == 0) {
            for (int& x : a) x = rnd(1, big ? 100000 : 24);
        } else if (shape == 1) {
            for (int& x : a) x = rnd(0, 4) ? 840 * (int)rnd(1, big ? 119 : 1) : (big ? 83160 : 12 * (int)rnd(1, 2));
            if (!big) for (int& x : a) x = x % 50 + 1;
        } else if (shape == 2) {
            int top = big ? 100000 : 30;
            for (int i = 0; i < n; i++) a[i] = max(1, top - 1 - i);
            a[n - 1] = top;
            if (big) for (int t = 0; t < 1000; t++) a[rnd(0, n - 2)] = rnd(1, top - 1);
        } else {
            for (int& x : a) x = rnd(1, 6);
        }
        cout << n << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
