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
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 4);
        // 0: random values and k, 1: multiples of one big prime packed near each other (the best d is not 2),
        // 2: many equal values with k = 0, 3 (small only): only 1s and primes, 4 (small only): tiny values
        int V = big ? 100000 : 40, k;
        vector<int> a(n);
        if (shape == 0) {
            k = big ? rnd(0, 3000) : rnd(0, 12);
            for (int& x : a) x = rnd(1, V);
        } else if (shape == 1) {
            int p = big ? 9973 : 7;
            k = big ? rnd(3, 6) * p : rnd(1, 3) * p;
            for (int& x : a) x = rng() % 3 ? p * (int)rnd(1, V / p) : 2 * (int)rnd(1, V / 2);
            if (big) for (int& x : a) if (x % p == 0 && rnd(0, 1)) x = p * (int)rnd(4, 7);
        } else if (shape == 2) {
            k = 0;
            for (int& x : a) x = rnd(0, 2) ? (big ? 99991 : 13) : (int)rnd(1, V);
        } else if (shape == 3) {
            k = rnd(0, 10);
            int pr[] = {1, 1, 2, 3, 5, 7, 11, 13};
            for (int& x : a) x = pr[rnd(0, 7)];
        } else {
            k = rnd(0, 3);
            for (int& x : a) x = rnd(1, 6);
        }
        cout << n << ' ' << k << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
    }
}
