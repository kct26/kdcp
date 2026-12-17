#include <bits/stdc++.h>
using namespace std;
int n, h;
int a[1005];
int main () {
  cin >> n >> h;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
  }
  int ans = 0;
  for (int i = 1; i <= n; i++) {
    if (a[i] <= h) {
      ans++;  
    }
    else {
      ans += 2; 
    }
  }
  cout << ans; 
  return 0; 
}
