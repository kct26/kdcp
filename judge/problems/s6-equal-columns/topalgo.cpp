#include <bits/stdc++.h>
using namespace std;
int n, m; 
int a[50005][11]; 
int sum[50005][11]; 
vector <int> k[50005]; 
int main () {
  int numTest;
  cin >> numTest; 
  for (int testCase = 0; testCase < numTest; testCase++) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      for (int j = 1; j <= m; j++) {
        cin >> a[i][j]; 
      }
    }  
    for (int j = 1; j <= m; j++) {
      for (int i = 1; i <= n; i++) {
        sum[i][j] = sum[i - 1][j] + a[i][j]; 
      }
    }
    for (int i = 0; i <= n; i++) {
      k[i].clear(); 
    }
    for (int i = 0; i <= n; i++) {
      for (int j = 1; j < m; j++) {
        k[i].push_back(sum[i][j] - sum[i][j + 1]); 
      }
    }
    map <vector <int>, int> cnt;
    cnt[k[0]] = 1;
    long long ans = 0; 
    for (int i = 1; i <= n; i++) {
      ans += cnt[k[i]]; 
      cnt[k[i]]++; 
    } 
    cout << ans << endl; 
  }
  return 0; 
}
