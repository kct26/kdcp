#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    long long K; 
    cin >> n >> K; 
    vector <int> a(n), b(n), x(n); 
    for (int i = 0; i < n; i++) {
      cin >> a[i] >> b[i] >> x[i];
    }
    priority_queue <pair <long long, int>> pq; 
    long long add = 0LL; 
    for (int i = 0; i < n; i++) {
      pq.push(make_pair(a[i] - add, i));
      add += x[i];
      K -= x[i];
      int ans = 0; 
      while (pq.empty() == false && pq.top().first >= K) {
        int id = pq.top().second; 
        K -= b[id]; 
        add += b[id]; 
        pq.pop(); 
        ans++; 
      }   
      cout << ans << ' '; 
    }
    cout << endl;
  }
  return 0; 
}
