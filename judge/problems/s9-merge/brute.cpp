#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, m; cin >> n >> m;
        vector<long long> c(n + m);
        for (auto& x : c) cin >> x;
        sort(c.begin(), c.end());
        for (int k = 0; k < n + m; k++) cout << c[k] << " \n"[k + 1 == n + m];
    }
}
