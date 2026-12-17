#include <bits/stdc++.h>
using namespace std; 
int main() {
  int numTest; 
  cin >> numTest; 
  int sumn = 0; 
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n; 
    cin >> n;
    sumn += n; 
    vector <int> a(n), position(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      a[i]--;
      position[a[i]] = i; 
    } 
    set <int> myset; 
    myset.insert(-1);
    myset.insert(n); 
    function <int(int)> findLarger = [&](int p) {
      set <int>::iterator it = myset.upper_bound(p); 
      if (it == myset.end()) {
        return -2; 
      }
      return (*it);
    };
    function <int(int)> findSmaller = [&](int p) {
      set <int>::iterator it = myset.lower_bound(p); 
      if (it == myset.begin()) {
        return -2; 
      }
      it--; 
      return (*it); 
    };
    long long ans = 0LL; 
    for (int x = n - 1; x >= 0; x--) {
      int p = position[x]; 
      int pLeft = findSmaller(p); 
      int pRight = findLarger(p);
      int pNext = findSmaller(pLeft);
      if (pNext != -2) {
        ans += (long long) (x + 1) * (pLeft - pNext) * (pRight - p);   
      }
      pNext = findLarger(pRight);
      if (pNext != -2) {
        ans += (long long) (x + 1) * (p - pLeft) * (pNext - pRight); 
      }
      myset.insert(p);  
    }
    cout << ans << endl;
  }
  return 0; 
}
