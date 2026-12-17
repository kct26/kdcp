#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    vector <int> b(n);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
      cin >> b[i];
    }
    int ans = -1;
    for (int bit = 20; bit >= 0; bit--) {
      int cnt = 0;
      int last = -1;
      for (int i = 0; i < n; i++) {
        int bita = (a[i] & (1 << bit)) > 0;
        int bitb = (b[i] & (1 << bit)) > 0;
        cnt += bita + bitb;
        cnt %= 2;
        if (bita != bitb) {
          last = i;
        }
      }
      if (cnt % 2 == 0) {
        continue;
      }
      if (last % 2 == 0) {
        ans = 0;
      }
      else {
        ans = 1;
      }
      break;
    }
    if (ans == 0) {
      cout << "Ajisai";
    }
    else if (ans == 1) {
      cout << "Mai";
    }
    else {
      cout << "Tie";
    }
    cout << endl;
  }
  return 0;
}
