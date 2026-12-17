#include <bits/stdc++.h>
using namespace std;
int n; 
int a[200005]; 
stack <int> candidate; 
int main () {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> a[i]; 
  }
  candidate.push(0); 
  for (int i = 1; i <= n; i++) {
    while (candidate.empty() == false && a[candidate.top()] >= a[i]) {
      candidate.pop();
    }
    cout << candidate.top() << ' ';
    candidate.push(i);
  }
  return 0; 
}
