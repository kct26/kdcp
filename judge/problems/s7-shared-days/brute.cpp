#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<vector<int>> days(n);
        for (auto& v : days) {
            int k; cin >> k;
            v.resize(k);
            for (int& d : v) cin >> d;
        }
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int c = 0;
                for (int x : days[i])
                    for (int y : days[j]) c += x == y;
                best = max(best, c);
            }
        cout << best << '\n';
    }
}
