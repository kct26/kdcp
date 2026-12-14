#include <bits/stdc++.h>
using namespace std;

// Try every subsequence that keeps each letter once (exponential).
string s, best, cur;
int need;
bool used[26];

void go(int i) {
    if ((int)cur.size() == need) {
        if (best.empty() || cur < best) best = cur;
        return;
    }
    if (i == (int)s.size()) return;
    int c = s[i] - 'a';
    if (!used[c]) {
        used[c] = true; cur.push_back(s[i]);
        go(i + 1);
        used[c] = false; cur.pop_back();
    }
    go(i + 1);
}

int main() {
    int T; cin >> T;
    while (T--) {
        cin >> s;
        need = set<char>(s.begin(), s.end()).size();
        best.clear(); cur.clear();
        go(0);
        cout << best << '\n';
    }
}
