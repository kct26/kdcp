#include <bits/stdc++.h>
using namespace std;
int main() {
  int n;
  cin >> n; 
  vector <int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i]; 
  }
  long long ans = 0LL; 
  for (int j = 0; j <= 30; j++) {
    int cnt = 0; 
    for (int i = 0; i < n; i++) {
      if ((a[i] & (1 << j)) > 0) {
        cnt++;   
      }
    }
    ans += 1LL * cnt * (cnt - 1) / 2 * (1LL << (long long) j);
  }
  cout << ans;
  return 0; 
}
