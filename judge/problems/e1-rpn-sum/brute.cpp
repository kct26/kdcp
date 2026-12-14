#include <bits/stdc++.h>
using namespace std;

// With only '+', the value is the sum of all numbers.
int main() {
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        long long s = 0;
        for (int i = 0; i < n; i++) {
            string tok; cin >> tok;
            if (tok != "+") s += stoll(tok);
        }
        cout << s << '\n';
    }
}
