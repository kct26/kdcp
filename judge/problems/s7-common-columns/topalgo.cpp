#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, m, numQueries;
    cin >> n >> m >> numQueries;
    vector <bitset <4096>> a(n);
    for (int i = 0; i < n; i++) {
      string s;
      cin >> s;
      for (int j = 0; j < m; j++) {
        if (s[j] == '1') {
          a[i].set(j);
        }
      }
    }
    for (int query = 0; query < numQueries; query++) {
      int k;
      cin >> k;
      bitset <4096> f;
      f.set();
      for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        x--;
        f &= a[x];
      }
      cout << f.count() << endl;
    }
  }
  return 0;
}
