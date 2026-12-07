#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        map<int, int> seen;                     // prefix XOR value -> how many times so far
        seen[0] = 1;
        int pre = 0;
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int a; cin >> a;
            pre ^= a;
            auto it = seen.find(pre ^ k);
            if (it != seen.end()) ans += it->second;
            seen[pre]++;
        }
        cout << ans << '\n';
    }
}
