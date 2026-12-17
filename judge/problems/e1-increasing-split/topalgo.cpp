#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    multiset <int> myset;
    for (int i = 0; i < n; i++) {
      multiset <int>::iterator it = myset.lower_bound(a[i]); 
      if (it != myset.begin()) {
        it--; 
        myset.erase(it);    
      }
      myset.insert(a[i]);
    }   
    cout << (int) myset.size() << endl;
  }
  return 0;
}
