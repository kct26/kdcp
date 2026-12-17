#include <bits/stdc++.h> 
using namespace std;
int n, numQueries;
int a[200005]; 
long long sum[200005]; 
int main () {
  cin >> n >> numQueries;
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    sum[i] = sum[i - 1] ^ a[i]; 
  }
  for (int query= 0; query < numQueries; query++) {
    int l, r;
    cin >> l >> r;
    cout << (sum[r] ^ sum[l - 1]) << endl;
  }
  return 0;
}
