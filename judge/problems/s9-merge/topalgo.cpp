#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n, m;
    cin >> n >> m;
    vector <int> a(n), b(m);
    for (int i = 0; i < n; i++) {
      cin >> a[i];
    }
    for (int i = 0; i < m; i++) {
      cin >> b[i];
    }
    int pa = 0, pb = 0; 
    while (pa < n && pb < m) {
      if (a[pa] <= b[pb]) {
        cout << a[pa] << ' '; 
        pa++;
      }
      else {
        cout << b[pb] << ' ';
        pb++;
      }
    }
    while (pa < n) {
      cout << a[pa] << ' ';
      pa++;
    }
    while (pb < m) {
      cout << b[pb] << ' ';
      pb++;
    }
    cout << endl;
  }
  return 0; 
}
