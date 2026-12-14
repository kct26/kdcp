#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

string s;

void solve() {
    cin >> s;
    int n = s.size();
    int last[26];
    for (int c = 0; c < 26; c++) last[c] = -1;
    for (int i = 0; i < n; i++) last[s[i] - 'a'] = i;
    bool inStack[26] = {};
    string st;
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        if (inStack[c]) continue;
        // a bigger letter on top that comes again later can be taken later instead
        while (!st.empty() && st.back() > s[i] && last[st.back() - 'a'] > i) {
            inStack[st.back() - 'a'] = false;
            st.pop_back();
        }
        st.push_back(s[i]);
        inStack[c] = true;
    }
    cout << st << "\n";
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
