#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest; 
  cin >> numTest; 
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    int maxValue = n; 
    vector <bool> visited(n + 1, false);
    vector <int> b;
    set <int> myset; 
    int ans = n * 1000; 
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      if (a[i] <= n && visited[a[i]] == false) {
        visited[a[i]] = true; 
        continue; 
      }  
      b.push_back(a[i]); 
      maxValue = max(maxValue, a[i]);
    }   
    a.swap(b);
    vector <int> cnt(maxValue + 1, 0); 
    for (int i = 1; i <= n; i++) {
      if (visited[i] == false) {
        myset.insert(i);  
      }
    }
    if (myset.empty() == true) {
      cout << 0 << endl;
      continue;
    }
    for (auto x: a) {
      cnt[x]++; 
    }
    for (int k = 2; k <= maxValue; k++) {
      int x = k; 
      int numb = 0; 
      int steps = 1; 
      vector <int> save, saveValue; 
      while (true) {
        vector <int> tmp; 
        for (set <int>::iterator it = myset.begin(); it != myset.end(); it++) {
          int value = *it; 
          if (1LL * x * value > maxValue) {
            break; 
          }
          if (visited[value] == false && cnt[x * value] > 0) {
            tmp.push_back(value); 
            visited[value] = true;
            numb += steps;  
            cnt[x * value]--; 
            saveValue.push_back(x * value);
          }
        }
        for (auto v: tmp) {
          save.push_back(v);
          myset.erase(myset.find(v)); 
        }
        if (1LL * x * k <= maxValue) {
          x *= k; 
          steps++; 
        }
        else {
          break;
        }
      }
      if (myset.empty() == true) {
        ans = min(ans, numb);   
      }
      for (auto v: save) {
        myset.insert(v); 
        visited[v] = false; 
      }
      for (auto v: saveValue) {
        cnt[v]++; 
      }
    }
    cout << (ans == n * 1000 ? -1 : ans) << endl;
  }
  return 0; 
}
