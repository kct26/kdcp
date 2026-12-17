#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        int mx = *max_element(a.begin(), a.end()), best = 0;
        for (int d = 2; d <= mx; d++) {
            vector<int> b;
            for (int x : a) if (x % d == 0) b.push_back(x);
            sort(b.begin(), b.end());
            // try every chosen smallest element
            for (int i = 0; i < (int)b.size(); i++) {
                int c = 0;
                for (int j = i; j < (int)b.size() && b[j] - b[i] <= k; j++) c++;
                best = max(best, c);
            }
        }
        cout << best << '\n';
    }
}
