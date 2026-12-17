#include <bits/stdc++.h>
using namespace std;
vector <pair <int, int> > a; 
multiset <int> S; 
int n, k; 
bool comp(pair <int, int> a, pair <int, int> b) {
  return (a.second < b.second);
}
int main () {
  cin >> n >> k;
  for (int i = 1; i <= n; i++) {
    pair <int, int> movie; 
    cin >> movie.first >> movie.second;
    a.push_back(movie); 
  }
  sort(a.begin(), a.end(), comp); 
  for (int i = 1; i <= k; i++) {
    S.insert(0); 
  }                                             
  int ans = 0; 
  for (int i = 0; i < n; i++) {
    multiset <int>::iterator it = S.upper_bound(a[i].first); 
    if (it != S.begin()) {
      ans++;
      it--; 
      S.erase(it); 
      S.insert(a[i].second); 
    }
  }
  cout << ans; 
  return 0; 
}
