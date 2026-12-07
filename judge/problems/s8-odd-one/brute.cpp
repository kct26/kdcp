#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        map<long long, int> cnt;
        for (int i = 0; i < n; i++) { long long a; cin >> a; cnt[a]++; }
        for (auto [v, c] : cnt) if (c % 2) cout << v << '\n';
    }
}
