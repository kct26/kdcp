#include <bits/stdc++.h>
using namespace std;    
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  cout.tie(NULL);
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n; 
    cin >> n;
    vector <pair <int, int>> a(n); 
    priority_queue <int> pq; 
    for (int i = 0; i < n; i++) {
      cin >> a[i].first;
    }
    for (int i = 0; i < n; i++) {
      cin >> a[i].second;
    }
    sort(a.begin(), a.end());
    long long ans = 0LL;
    int maxR = a[n - 1].first;
    int p = n - 1;
    while (maxR > 0) {
      while (p >= 0 && a[p].first >= maxR) {
        pq.push(a[p].second);
        p--;
      }
      if (p < 0 && pq.empty() == true) {
        break;
      }
      if (pq.empty() == false) {
        ans += pq.top();
        pq.pop();
      }
      else {
        maxR = a[p].first;
        continue;
      }
      maxR--;
    }
    cout << ans << endl;
  }
  return 0;
}
