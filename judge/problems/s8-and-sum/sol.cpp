#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        long long total = 0;
        for (int b = 0; b < 30; b++) {
            long long run = 0, cnt = 0;         // cnt: segments whose AND has bit b
            for (int i = 0; i < n; i++) {
                if (a[i] >> b & 1) run++;
                else run = 0;
                cnt += run;                     // segments ending at i that keep bit b
            }
            total += cnt << b;
        }
        cout << total << '\n';
    }
}
