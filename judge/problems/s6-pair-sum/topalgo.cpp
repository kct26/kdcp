#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    long long M;
    cin >> M;
    vector <long long> a(n); 
    map <long long, int> f; 
    long long ans = 0LL;
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      ans += f[M - a[i]];
      f[a[i]]++;  
    }
    cout << ans << endl;
  }
  return 0; 
}
