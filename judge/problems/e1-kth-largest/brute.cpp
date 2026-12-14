#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        for (int i = k; i <= n; i++) {
            vector<int> p(a.begin(), a.begin() + i);
            sort(p.rbegin(), p.rend());
            cout << p[k - 1] << " \n"[i == n];
        }
    }
}
