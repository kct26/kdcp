#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, numQueries;
    cin >> n >> numQueries; 
    set <int> myset; 
    for (int i = 1; i <= n; i++) {
      myset.insert(i); 
    }
    for (int query = 0; query < numQueries; query++) {
      int type, l, r;
      cin >> type; 
      if (type == 1) {
        cin >> l >> r; 
        set <int>::iterator it = myset.lower_bound(l); 
        if (it != myset.end() && (*it) <= r) {
          cout << (*it) << endl; 
          myset.erase(it); 
        }
        else {
          cout << -1 << endl;
        }
      }
      else {
        int x;
        cin >> x;
        myset.insert(x);
      }
    }
  }
  return 0; 
}
