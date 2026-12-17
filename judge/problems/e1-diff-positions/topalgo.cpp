#include <bits/stdc++.h>
using namespace std;
const int MAX_M = 4096;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, m, q;
    cin >> n >> m >> q;
    vector <bitset<MAX_M>> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    for (int i = 0; i < q; i++) {
      int u, v;
      cin >> u >> v;
      u--;
      v--;
      cout << (a[u] ^ a[v]).count() << endl;
    }
  }
  return 0;
}
