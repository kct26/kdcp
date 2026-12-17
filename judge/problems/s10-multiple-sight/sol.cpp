#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const int MAXV = 100000;
    vector<vector<int>> divs(MAXV + 1);
    for (int d = 1; d <= MAXV; d++)
        for (int m = d; m <= MAXV; m += d) divs[m].push_back(d);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        int mx = 0;
        for (int& x : a) cin >> x, mx = max(mx, x);
        vector<vector<int>> pos(mx + 1);   // positions whose value is divisible by d, in order
        for (int i = 0; i < n; i++)
            for (int d : divs[a[i]]) pos[d].push_back(i);
        long long total = 0;
        vector<int> st;
        for (int d = 1; d <= mx; d++) {
            st.clear();
            for (int t = (int)pos[d].size() - 1; t >= 0; t--) {
                int p = pos[d][t];
                while (!st.empty() && a[st.back()] <= a[p]) st.pop_back();
                if (!st.empty()) total += st.back() - p;
                st.push_back(p);
            }
        }
        cout << total << '\n';
    }
}
