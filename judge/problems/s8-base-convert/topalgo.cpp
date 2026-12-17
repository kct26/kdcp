#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int numQueries;
    cin >> numQueries;
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type;
      if (type == 1) {
        string s;
        cin >> s;
        long long ans = 0LL;
        for (char c: s) {
          ans = 2 * ans + c - '0';
        }
        cout << ans << endl;
      }
      else {
        long long x;
        cin >> x;
        if (x == 0) {
          cout << 0 << endl;
          continue;
        }
        string ans;
        while (x > 0) {
          ans += char('0' + x % 2);
          x /= 2;
        }
        reverse(ans.begin(), ans.end());
        cout << ans << endl;
      }
    }
  }
  return 0;
}
