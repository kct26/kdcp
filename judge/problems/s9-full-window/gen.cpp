#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 8);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: many values with quota 1 (long windows), 1: quotas too large in total (-1),
        // 2: few values with bigger quotas
        int m = shape == 2 ? rnd(1, big ? 5 : 2) : rnd(1, big ? 1000 : n);
        m = min(m, n);
        vector<int> a(n), b(m + 1);
        for (auto& x : a) x = rnd(1, m);
        for (int i = 1; i <= m; i++) b[i] = shape == 0 ? 1 : shape == 1 ? rnd(1, 2 * n / m + 1) : rnd(1, big ? 30000 : 3);
        if (shape == 1 && big) b[1] = n;   // value 1 can never appear n times together with the others
        cout << n << ' ' << m << '\n';
        for (int i = 0; i < n; i++) cout << a[i] << " \n"[i + 1 == n];
        for (int i = 1; i <= m; i++) cout << b[i] << " \n"[i == m];
    }
}
