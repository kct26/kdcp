#include <bits/stdc++.h>
using namespace std;
int main () {
  int numTest;
  cin >> numTest;
  for (int testCase = 1; testCase <= numTest; testCase++) {
    long long n;
    cin >> n; 
    while (n % 2 == 0) {
      n /= 2; 
    }
    if (n == 1) {
      cout << "NO";
    }
    else {
      cout << "YES";
    }
    cout << endl;
  }
  return 0; 
}
