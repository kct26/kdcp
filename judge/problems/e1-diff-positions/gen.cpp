#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 500 : rnd(1, 5), m = big ? 4096 : rnd(1, 8), q = big ? 100000 : rnd(1, 6);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: random strings, 1: mostly 1s, 2: copies of one string with a few flips
        string base(m, '0');
        for (char& c : base) c = '0' + rnd(0, 1);
        cout << n << ' ' << m << ' ' << q << '\n';
        for (int i = 0; i < n; i++) {
            string t(m, '0');
            for (int j = 0; j < m; j++) {
                if (shape == 0) t[j] = '0' + rnd(0, 1);
                else if (shape == 1) t[j] = rnd(0, 9) ? '1' : '0';
                else t[j] = rnd(0, 20) ? base[j] : char('0' + '1' - base[j]);
            }
            cout << t << '\n';
        }
        for (int i = 0; i < q; i++) cout << rnd(1, n) << ' ' << rnd(1, n) << '\n';
    }
}
