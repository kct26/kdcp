#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<vector<int>> startAt(n + 1);
        for (int i = 0; i < n; i++) {
            int l, r; cin >> l >> r;
            startAt[l].push_back(r);
        }
        // give each number x to the started segment that ends soonest
        priority_queue<int, vector<int>, greater<int>> pq;
        bool ok = true;
        for (int x = 1; x <= n; x++) {
            for (int r : startAt[x]) pq.push(r);
            if (pq.empty()) continue;
            if (pq.top() < x) { ok = false; break; }
            pq.pop();
        }
        if (!pq.empty()) ok = false;
        cout << (ok ? "YES" : "NO") << '\n';
    }
}
