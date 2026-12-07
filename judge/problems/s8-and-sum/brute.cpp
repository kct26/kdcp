#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        long long total = 0;
        for (int l = 0; l < n; l++) {
            int cur = a[l];
            for (int r = l; r < n; r++) {
                cur &= a[r];
                total += cur;
            }
        }
        cout << total << '\n';
    }
}
