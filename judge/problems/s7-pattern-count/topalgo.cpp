#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    string s, t;
    cin >> n >> k;
    cin >> s >> t;
    bitset <100005> a, b, f;
    for (int i = 0; i < n; i++) {
      if (s[i] == '1') {
        a.set(i);
      }
      else {
        b.set(i);
      }
    }
    f.set();
    for (int i = 0; i < k; i++) {
      if (t[i] == '1') {
        f &= (a >> i);
      }
      else {
        f &= (b >> i);
      }
      if (f.none()) {
        break;
      }
    }
    int ans = 0;
    for (int i = 0; i + k <= n; i++) {
      if (f[i] == 1) {
        ans++;
      }
    }
    cout << ans << endl;
  }
  return 0;
}
