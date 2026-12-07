#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        sort(a.begin(), a.end());
        int best = INT_MAX;
        for (int i = 0; i + 1 < n; i++) best = min(best, a[i] ^ a[i + 1]);
        cout << best << '\n';
    }
}
