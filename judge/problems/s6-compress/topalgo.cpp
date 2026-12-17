#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    map <long long, int> id; 
    vector <long long> a(n); 
    for (int i = 0; i < n; i++) {
      cin >> a[i]; 
    }
    vector <long long> tmp = a; 
    sort(tmp.begin(), tmp.end()); 
    for (int i = 0; i < n; i++) {
      if (id.find(tmp[i]) != id.end()) {
        continue; 
      }
      int sz = (int) id.size(); 
      id[tmp[i]] = sz + 1; 
    }
    for (int i = 0; i < n; i++) {
      cout << id[a[i]] << ' ';
    }
    cout << endl;
  }
  return 0; 
}
