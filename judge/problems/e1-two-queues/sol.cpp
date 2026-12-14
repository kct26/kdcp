#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        queue<pair<int, int>> A, B;   // (label, value)
        for (int i = 1; i <= n; i++) { int x; cin >> x; A.push({i, x}); }
        vector<int> out;
        while (!A.empty() || !B.empty()) {
            auto& Q = !A.empty() ? A : B;
            auto [id, x] = Q.front();
            Q.pop();
            if (x == 1) out.push_back(id);
            else if (x % 2 == 0) B.push({id, x / 2});
            else A.push({id, x - 1});
        }
        for (int i = 0; i < n; i++) cout << out[i] << " \n"[i + 1 == n];
    }
}
