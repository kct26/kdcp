#include <bits/stdc++.h>
using namespace std;

// Keep every element ever created with an "alive" flag and scan from the start each time.
int main() {
    int T; cin >> T;
    while (T--) {
        int q; cin >> q;
        vector<int> label;
        vector<char> alive;
        for (int t = 1; t <= q; t++) {
            int type; cin >> type;
            if (type == 1) {
                int c; cin >> c;
                label.push_back(c); alive.push_back(1);
            } else if (type == 2) {
                int c; cin >> c;
                for (size_t i = 0; i < label.size(); i++)
                    if (alive[i] && label[i] == c) { alive[i] = 0; break; }
            } else {
                int ans = -1;
                for (size_t i = 0; i < label.size(); i++)
                    if (alive[i]) { ans = label[i]; break; }
                cout << ans << '\n';
            }
        }
    }
}
