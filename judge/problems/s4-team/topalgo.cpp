#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, k;
    cin >> n >> k; 
    vector <pair <int, int>> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i].first >> a[i].second; 
    }
    sort(a.begin(), a.end());
    reverse(a.begin(), a.end());
    long long sum = 0LL; 
    priority_queue <int> pq;
    for (int i = 0; i < k; i++) {
      sum += a[i].second; 
      pq.push(a[i].second); 
    }
    long long ans = a[k - 1].first - sum; 
    for (int i = k; i < n; i++) {
      sum -= pq.top();
      pq.pop();
      pq.push(a[i].second); 
      sum += a[i].second;
      ans = max(ans, a[i].first - sum); 
    }
    cout << ans << endl;
  }
  return 0; 
}
