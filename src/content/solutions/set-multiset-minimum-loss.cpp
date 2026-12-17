#include <bits/stdc++.h>
using namespace std;
set <long long> myset;
long long p[200005];
int n;  
int main () {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> p[i]; 
  }
  long long ans = 10000000000000007LL; 
  for (int i = 1; i <= n; i++) {
    set <long long>::iterator it = myset.upper_bound(p[i]);
    if (it != myset.end()) {
      long long lastPrice = *it;
      if (lastPrice > p[i]) {
        ans = min(ans, lastPrice - p[i]);   
      }
    } 
    myset.insert(p[i]);
  }
  cout << ans; 
  return 0; 
}
