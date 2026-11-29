#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, k; string s, t;
        cin >> n >> k >> s >> t;
        int cnt = 0;
        for (int l = 0; l + k <= n; l++) {
            bool same = true;
            for (int j = 0; j < k && same; j++) same = s[l + j] == t[j];
            cnt += same;
        }
        cout << cnt << '\n';
    }
}
