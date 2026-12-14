#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;

void solve() {
    cin >> n;
    vector<vector<int>> startAt(n + 1);   // right ends of the segments starting at each x
    for (int i = 1; i <= n; i++) {
        int l, r;
        cin >> l >> r;
        startAt[l].push_back(r);
    }
    priority_queue<int, vector<int>, greater<int>> pq;   // segments waiting, by right end
    for (int x = 1; x <= n; x++) {
        for (int r : startAt[x]) pq.push(r);
        if (pq.empty()) continue;
        // the waiting segment that ends soonest gets x
        if (pq.top() < x) {
            cout << "NO\n";
            return;
        }
        pq.pop();
    }
    cout << (pq.empty() ? "YES" : "NO") << "\n";
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    if (fopen("input.txt", "r")) {
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    }

    int test = 1;
    cin >> test;
    while (test--) {
        solve();
    }
    return 0;
}
