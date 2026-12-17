#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    string s;
    cin >> n >> s; 
    vector <int> sum(n + 1); 
    for (int i = 1; i <= n; i++) {
      sum[i] = sum[i - 1] + s[i - 1] - '0'; 
    }
    map <int, int> f; 
    f[0] = 1; 
    long long ans = 0LL;
    for (int i = 1; i <= n; i++) {
      ans += f[sum[i] - i];
      f[sum[i] - i]++;   
    }
    cout << ans << endl;
  }
  return 0; 
}
