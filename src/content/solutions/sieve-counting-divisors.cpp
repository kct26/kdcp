#include <bits/stdc++.h>
using namespace std;
const int lim = 1000000;
int numDivisors[lim + 5]; 
void countDivisors() {
  for (int i = 1; i <= lim; i++) {
    for (int j = i; j <= lim; j += i) {
      numDivisors[j]++; 
    }
  }
}
int main() {
  countDivisors(); 
  int numQueries; 
  cin >> numQueries; 
  for (int query = 1; query <= numQueries; query++) {
    int n;
    cin >> n;
    cout << numDivisors[n] << endl;
  }
  return 0; 
}
