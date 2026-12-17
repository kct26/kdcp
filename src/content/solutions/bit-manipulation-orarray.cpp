#include <bits/stdc++.h>
using namespace std;
int n;
int a[100005]; 
int lastBit[20];  
int main () {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> a[i]; 
  }
  set <int> myset; 
  for (int bit = 0; bit <= 19; bit++) {
    lastBit[bit] = -1; 
  }
  for (int i = 1; i <= n; i++) {
    vector <pair <int, int> > save; 
    for (int bit = 0; bit <= 19; bit++) {
      if (lastBit[bit] != -1) {
        save.push_back(make_pair(lastBit[bit], bit)); 
      }
    }
    sort(save.begin(), save.end());
    myset.insert(a[i]);
    int curValue = a[i]; 
    while (save.empty() == false) {
      pair <int, int> pr = save.back();
      int nearest = pr.first; 
      while (true) { 
        pr = save.back(); 
        save.pop_back();
        curValue |= (1 << pr.second);
        if (save.empty() == true || nearest != save.back().first) {
          break; 
        }
      }
      myset.insert(curValue);    
    }
    for (int bit = 0; bit <= 19; bit++) {
      if ((a[i] & (1 << bit)) > 0) {
        lastBit[bit] = i;
      }
    }  
  }
  cout << (int) myset.size() << endl; 
  return 0; 
}
