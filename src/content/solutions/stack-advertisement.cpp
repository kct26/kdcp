#include <bits/stdc++.h>
using namespace std;
stack <int> mystack;
int n; 
int a[200005]; 
int prePos[200005], sufPos[200005]; 
int main () {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> a[i]; 
  }
  mystack.push(0); 
  for (int i = 1; i <= n; i++) {
    while (a[mystack.top()] >= a[i]) {
      mystack.pop(); 
    }    
    prePos[i] = mystack.top(); 
    mystack.push(i); 
  }
  while (mystack.empty() == false) {
    mystack.pop(); 
  }
  mystack.push(n + 1);
  for (int i = n; i >= 1; i--) {
    while (a[mystack.top()] >= a[i]) {
      mystack.pop(); 
    }
    sufPos[i] = mystack.top(); 
    mystack.push(i);  
  }
  long long ans = -1; 
  for (int i = 1; i <= n; i++) {
    ans = max(ans, 1LL * a[i] * (sufPos[i] - prePos[i] - 1)); 
  }
  cout << ans; 
  return 0;
}
