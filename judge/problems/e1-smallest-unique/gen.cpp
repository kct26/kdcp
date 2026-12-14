#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int n = big ? 200000 : rnd(1, 10);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: all 26 letters, 1: few letters, 2: letters mostly decreasing
        int letters = shape == 1 ? rnd(1, 4) : (big ? 26 : rnd(2, 6));
        string s(n, 'a');
        for (int i = 0; i < n; i++) {
            if (shape == 2) s[i] = 'a' + (letters - 1 - (long long)i * letters / n + rnd(0, 1)) % letters;
            else s[i] = 'a' + rnd(0, letters - 1);
        }
        cout << s << '\n';
    }
}
