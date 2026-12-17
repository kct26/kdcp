#include <bits/stdc++.h> 
using namespace std;
int main () {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int a, b;
    cin >> a >> b;
    if ((a + b) % 3 != 0) {
      cout << "NO" << endl; 
    }
    else {
      int sum = (a + b) / 3; 
      if (sum <= a && sum <= b) {
        cout << "YES" << endl; 
      }
      else {
        cout << "NO" << endl;
      }
    }
  }
  return 0;
}
