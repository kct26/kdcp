#include <bits/stdc++.h>
using namespace std;

const int N = 100000;
bitset<N> one, zero, ok;                        // positions of 1s / 0s in s; starts that still match

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, k; string s, t;
        cin >> n >> k >> s >> t;
        one.reset(); zero.reset();
        for (int i = 0; i < n; i++) {
            if (s[i] == '1') one[i] = 1;
            else zero[i] = 1;
        }
        ok.set();
        for (int j = 0; j < k; j++) ok &= (t[j] == '1' ? one : zero) >> j;
        cout << ok.count() << '\n';
    }
}
