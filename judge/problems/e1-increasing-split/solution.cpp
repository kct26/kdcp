#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;

void solve() {
    cin >> n;
    multiset<int> ends;   // the last element of every subsequence so far
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        // extend the subsequence with the largest end that is still smaller than x
        auto it = ends.lower_bound(x);
        if (it != ends.begin()) {
            it--;
            ends.erase(it);
        }
        ends.insert(x);
    }
    cout << ends.size() << "\n";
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
