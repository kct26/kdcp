#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    priority_queue <int> pq; 
    vector <vector <int>> save(n + 1); 
    for (int i = 0; i < n; i++) {
      int d, w;
      cin >> d >> w;
      save[d].push_back(w);    
    }
    long long ans = 0LL; 
    for (int i = n; i >= 1; i--) {
      for (auto w: save[i]) {
        pq.push(w); 
      }
      if (pq.empty() == false) {
        ans += pq.top(); 
        pq.pop();
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
