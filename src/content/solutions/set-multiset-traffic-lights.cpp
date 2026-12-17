#include <bits/stdc++.h>  
using namespace std;
int x, n; 
int p[200005]; 
set <pair <int, int>> myset; 
priority_queue <int> pq, pq1; 
int main () {
  cin >> x >> n;
  for (int i = 1; i <= n; i++) {
    cin >> p[i]; 
  }
  myset.insert(make_pair(0, x));
  pq.push(x);  
  for (int i = 1; i <= n; i++) {
    set <pair <int, int>>::iterator it = myset.upper_bound(make_pair(p[i], p[i]));
    it--;
    pair <int, int> segment = *it;
    int len = segment.second;
    int l = segment.first; 
    int r = segment.first + len; 
    int mid = p[i];
    myset.erase(it);
    pq1.push(len); 
    myset.insert(make_pair(l, mid - l));
    myset.insert(make_pair(mid, r - mid));
    pq.push(mid - l);
    pq.push(r - mid);
    while (pq.empty() == false && pq1.empty() == false && pq.top() == pq1.top()) {
      pq.pop();
      pq1.pop(); 
    }  
    cout << pq.top() << ' '; 
  }
  return 0;
}
