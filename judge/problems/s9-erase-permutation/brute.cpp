#include <bits/stdc++.h>
using namespace std;

int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        int ops = 0;
        while (!a.empty()) {
            int i = min_element(a.begin(), a.end()) - a.begin();
            int j = max_element(a.begin(), a.end()) - a.begin();
            a.erase(a.begin() + min(i, j), a.begin() + max(i, j) + 1);
            ops++;
        }
        cout << ops << '\n';
    }
}
