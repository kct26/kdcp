#include <bits/stdc++.h>
using namespace std;
int numQuery, x, mex = 0; 
int cnt[400005]; 
int main () {
  cin >> numQuery >> x;
  for (int i = 1; i <= numQuery; i++) {
    int value;
    cin >> value;
    cnt[value % x]++;
    while (true) {
      if (cnt[mex % x] > 0) {
        cnt[mex % x]--; 
        mex++; 
      }
      else {
        break; 
      }
    }   
    cout << mex << endl; 
  }
  return 0; 
}
