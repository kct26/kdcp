#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    int ans = 0;
    stack <pair <int, int>> mystack; 
    for (int i = 0; i < n; i++) {
      int cnt = 0; 
      while (mystack.empty() == false && mystack.top().first < a[i]) {
        cnt = max(cnt + 1, mystack.top().second);
        mystack.pop();   
      }  
      mystack.push(make_pair(a[i], cnt)); 
    }
    while (mystack.empty() == false) {
      ans = max(ans, mystack.top().second); 
      mystack.pop();
    }
    cout << ans << endl;
  }
  return 0; 
}
