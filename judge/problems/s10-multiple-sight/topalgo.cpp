#include <bits/stdc++.h>
using namespace std;
vector <int> list_divisors[100005]; 
void erathones() {
  for (int i = 1; i <= 100000; i++) {
    for (int j = i; j <= 100000; j += i) {
      list_divisors[j].push_back(i);  
    }
  }
}
int main() {
  erathones(); 
  int numTest; 
  cin >> numTest; 
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    vector <int> a(n);
    int maxValue = 0; 
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      maxValue = max(maxValue, a[i]); 
    }                                       
    vector <vector <int>> list_positions(maxValue + 1);
    for (int i = 0; i < n; i++) {
      for (auto d: list_divisors[a[i]]) {
        list_positions[d].push_back(i);
      }
    }
    long long ans = 0LL;
    for (int d = 1; d <= maxValue; d++) {
      stack <int> mystack;  
      for (int i = (int) list_positions[d].size() - 1; i >= 0; i--) {
        int p = list_positions[d][i]; 
        while (mystack.empty() == false && a[mystack.top()] <= a[p]) {
          mystack.pop(); 
        }
        if (mystack.empty() == false) {
          ans += mystack.top() - p; 
        }
        mystack.push(p);
      }
    } 
    cout << ans << endl; 
  }
  return 0; 
}
