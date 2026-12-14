#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lb = long double;

const int MOD = 1000000007;
const int MAX = 200005;

int n;

void solve() {
    cin >> n;
    stack<ll> st;
    for (int i = 1; i <= n; i++) {
        string tok;
        cin >> tok;
        if (tok == "+") {
            // the two operands are the top two values
            ll b = st.top(); st.pop();
            ll a = st.top(); st.pop();
            st.push(a + b);
        } else {
            st.push(stoll(tok));
        }
    }
    cout << st.top() << "\n";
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
