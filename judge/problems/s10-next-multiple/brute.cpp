#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) {
            int ans = -1;
            for (int j = i + 1; j <= n; j++)
                if (a[j] % a[i] == 0) { ans = j; break; }
            cout << ans << " \n"[i == n];
        }
    }
}
