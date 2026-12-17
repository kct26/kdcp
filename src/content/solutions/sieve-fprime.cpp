#include <bits/stdc++.h>
using namespace std;
bool isPrime[10000005]; 
const int lim = 10000000;
int numQueries; 
void erathones() {
  for (int i = 2; i <= lim; i++) {
    isPrime[i] = true; 
  }
  for (int i = 2; i <= lim; i++) {
    if (isPrime[i] == true) {
      for (int j = 2 * i; j <= lim; j += i) {
        isPrime[j] = false;
      }
    }
  }
}
int main() {
  ios_base::sync_with_stdio(false);
  erathones(); 
  cin >> numQueries; 
  for (int query = 1; query <= numQueries; query++) {
    int n;
    cin >> n;
    if (isPrime[n] == true) {
      cout << "YES";
    }
    else {
      cout << "NO";
    }
    cout << endl; 
  }
  return 0;
}
