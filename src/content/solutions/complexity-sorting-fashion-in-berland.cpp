#include <bits/stdc++.h>
using namespace std;
int n; 
vector <int> a; 
int main () {
  cin >> n; 
  int countZero = 0; 
  a.resize(n); 
  for (int i = 0; i < n; i++) {
    cin >> a[i]; 
    if (a[i] == 0) {
      countZero++; 
    }
  }
  if ((countZero == 1 && n > 1) || (countZero == 0 && n == 1)) {
    cout << "YES"; 
  }
  else {
    cout << "NO"; 
  }
  return 0; 
}
