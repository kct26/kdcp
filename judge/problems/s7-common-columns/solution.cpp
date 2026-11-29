#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 305;

bitset<4096> row[MAX];
int n, m, q;

void solve() {
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        row[i].reset();
        for (int j = 0; j < m; j++) {
            if (s[j] == '1') row[i][j] = 1;
        }
    }
    while (q--) {
        int t;
        cin >> t;
        int x;
        cin >> x;
        bitset<4096> common = row[x];   // start from the first chosen row, not from all ones
        for (int i = 1; i < t; i++) {
            cin >> x;
            common &= row[x];
        }
        cout << common.count() << "\n";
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
