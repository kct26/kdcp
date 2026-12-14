#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        string s; cin >> s;
        int n = s.size();
        vector<int> last(26, -1);
        for (int i = 0; i < n; i++) last[s[i] - 'a'] = i;
        vector<bool> inStack(26, false);
        string st;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (inStack[c]) continue;
            while (!st.empty() && st.back() > s[i] && last[st.back() - 'a'] > i) {
                inStack[st.back() - 'a'] = false;
                st.pop_back();
            }
            st.push_back(s[i]);
            inStack[c] = true;
        }
        cout << st << '\n';
    }
}
