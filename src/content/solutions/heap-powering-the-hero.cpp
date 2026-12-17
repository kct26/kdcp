#include <bits/stdc++.h>
using namespace std; 
int numTest;
int n;
int a[200005];
int main () {
  cin >> numTest;
  for (int testCase = 1; testCase <= numTest; testCase++) {
    cin >> n;
    for (int i = 1; i <= n; i++) {
      cin >> a[i]; 
    }
    priority_queue <int> mypq; 
    long long ans = 0LL; 
    for (int i = 1; i <= n; i++) {
      if (a[i] == 0) {
        if (mypq.empty() == false) {
          ans += mypq.top();
          mypq.pop(); 
        }  
      }
      else {
        mypq.push(a[i]); 
      }
    }
    cout << ans << endl;
  }
  return 0; 
}
