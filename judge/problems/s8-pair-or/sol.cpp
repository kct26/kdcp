#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        long long pairs = 1LL * n * (n - 1) / 2;
        long long total = 0;
        for (int b = 0; b < 30; b++) {
            long long zero = 0;                     // numbers without bit b
            for (int x : a) if (!(x >> b & 1)) zero++;
            long long withBit = pairs - zero * (zero - 1) / 2;   // pairs whose OR has bit b
            total += withBit << b;
        }
        cout << total << '\n';
    }
}
