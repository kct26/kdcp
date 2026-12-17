#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int numQueries; 
    cin >> numQueries; 
    int maxLength = -1;
    vector <pair <string, vector <int>>> save; 
    for (int query = 0; query < numQueries; query++) {
      string t; 
      cin >> t; 
      vector <int> list_pos; 
      int cnt;
      cin >> cnt; 
      for (int j = 0; j < cnt; j++) {
        int pos;
        cin >> pos;
        pos--; 
        maxLength = max(maxLength, (int) t.size() + pos); 
        list_pos.push_back(pos);
      }
      save.push_back(make_pair(t, list_pos));  
    }
    string ans(maxLength, 'a'); 
    set <int> myset;
    for (int i = 0; i < maxLength; i++) {
      myset.insert(i); 
    }
    for (auto [t, list_pos]: save) {
      for (int j = 0; j < (int) list_pos.size(); j++) {
        int pos = list_pos[j];
        while (true) {
          set <int>::iterator it = myset.lower_bound(pos);
          if (it != myset.end() && ((*it) - pos < (int) t.size())) {
            ans[*it] = t[(*it) - pos]; 
            myset.erase(it); 
          }
          else {
            break;
          } 
        }
      }   
    } 
    cout << ans << endl;  
  }
  return 0; 
}
