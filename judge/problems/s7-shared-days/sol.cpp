#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<bitset<31>> days(n);             // bit d set <=> free on day d
        for (int i = 0; i < n; i++) {
            int k; cin >> k;
            while (k--) { int d; cin >> d; days[i][d] = 1; }
        }
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                best = max(best, (int)(days[i] & days[j]).count());
        cout << best << '\n';
    }
}
