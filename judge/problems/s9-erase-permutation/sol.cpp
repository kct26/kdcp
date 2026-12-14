#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n), pos(n + 1);
        for (int i = 0; i < n; i++) { cin >> a[i]; pos[a[i]] = i; }
        set<int> alive;
        for (int i = 0; i < n; i++) alive.insert(alive.end(), i);
        vector<char> gone(n + 2, 0);
        int lo = 1, hi = n, ops = 0;
        while (true) {
            while (lo <= n && gone[lo]) lo++;
            while (hi >= 1 && gone[hi]) hi--;
            if (lo > hi) break;
            int p = min(pos[lo], pos[hi]), q = max(pos[lo], pos[hi]);
            auto it = alive.lower_bound(p);
            while (it != alive.end() && *it <= q) {
                gone[a[*it]] = 1;
                it = alive.erase(it);
            }
            ops++;
        }
        cout << ops << '\n';
    }
}
