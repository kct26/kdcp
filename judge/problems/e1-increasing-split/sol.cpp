#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        multiset<int> ends;   // last element of each subsequence
        for (int i = 0; i < n; i++) {
            int x; cin >> x;
            auto it = ends.lower_bound(x);
            if (it != ends.begin()) ends.erase(prev(it));
            ends.insert(x);
        }
        cout << ends.size() << '\n';
    }
}
