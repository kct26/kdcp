#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int q; cin >> q;
        vector<char> removed(q + 1, 0);
        map<int, deque<int>> byLabel;          // label -> creation times still alive
        deque<pair<int, int>> all;             // (creation time, label)
        for (int t = 1; t <= q; t++) {
            int type; cin >> type;
            if (type == 1) {
                int c; cin >> c;
                byLabel[c].push_back(t);
                all.push_back({t, c});
            } else if (type == 2) {
                int c; cin >> c;
                removed[byLabel[c].front()] = 1;
                byLabel[c].pop_front();
            } else {
                while (!all.empty() && removed[all.front().first]) all.pop_front();
                cout << (all.empty() ? -1 : all.front().second) << '\n';
            }
        }
    }
}
