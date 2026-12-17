#include <bits/stdc++.h> 
using namespace std;
long long n; 
int main () {
  cin >> n;
  long long ans = n * (n + 1) / 2; 
  for (int i = 1; i < n; i++) {
    long long x;
    cin >> x;
    ans -= x; 
  }
  cout << ans;
  return 0;
}
