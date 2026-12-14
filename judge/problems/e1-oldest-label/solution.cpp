#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int q;
bool removedAt[MAX];

void solve() {
    cin >> q;
    map<int, queue<int>> byLabel;      // label -> creation times of its living elements
    queue<pair<int, int>> all;         // (creation time, label) in creation order
    for (int t = 1; t <= q; t++) {
        removedAt[t] = false;
        int type;
        cin >> type;
        if (type == 1) {
            int c;
            cin >> c;
            byLabel[c].push(t);
            all.push({t, c});
        } else if (type == 2) {
            int c;
            cin >> c;
            removedAt[byLabel[c].front()] = true;   // the oldest one with label c
            byLabel[c].pop();
        } else {
            // throw away removed elements at the front
            while (!all.empty() && removedAt[all.front().first]) all.pop();
            if (all.empty()) cout << -1 << "\n";
            else cout << all.front().second << "\n";
        }
    }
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
