#include <bits/stdc++.h>
using namespace std;
int n, x; 
map <int, int> position; 
int main () {
  cin >> n >> x;
  for (int i = 1; i <= n; i++) {
    int value; 
    cin >> value;
    if (value < x) {
      if (position.find(x - value) != position.end()) {
        cout << position[x - value] << ' ' << i; 
        return 0; 
      }
      position[value] = i;
    }
  }
  cout << "IMPOSSIBLE";
  return 0;
}
