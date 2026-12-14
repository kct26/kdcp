#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;

void solve() {
    cin >> n;
    queue<pair<int, int>> A, B;   // (label, value)
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        A.push({i, x});
    }
    while (!A.empty() || !B.empty()) {
        pair<int, int> job;
        if (!A.empty()) {   // A always goes first
            job = A.front();
            A.pop();
        } else {
            job = B.front();
            B.pop();
        }
        int id = job.first, x = job.second;
        if (x == 1) cout << id << " ";
        else if (x % 2 == 0) B.push({id, x / 2});
        else A.push({id, x - 1});
    }
    cout << "\n";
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
