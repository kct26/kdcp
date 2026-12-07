#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        int best = INT_MAX;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) best = min(best, a[i] ^ a[j]);
        cout << best << '\n';
    }
}
