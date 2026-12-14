#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        stack<long long> st;
        for (int i = 0; i < n; i++) {
            string tok; cin >> tok;
            if (tok == "+") {
                long long b = st.top(); st.pop();
                long long a = st.top(); st.pop();
                st.push(a + b);
            } else {
                st.push(stoll(tok));
            }
        }
        cout << st.top() << '\n';
    }
}
