#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, m;
    cin >> n >> m;
    vector <int> a(n), b(m + 1), cnt(m + 1);
    for (int &x : a) {
      cin >> x;
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    int l = 0, tot = 0, ans = n + 1;
    for (int r = 0; r < n; r++) {
      cnt[a[r]]++;
      if (cnt[a[r]] == b[a[r]]) {
        tot++;
      }
      while (tot == m) {
        ans = min(ans, r - l + 1);
        if (cnt[a[l]] == b[a[l]]) {
          tot--;
        }
        cnt[a[l]]--;
        l++;
      }
    }
    cout << (ans == n + 1 ? -1 : ans) << endl;
  }
  return 0;
}
