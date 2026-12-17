#include <bits/stdc++.h>
using namespace std; 
int main() {
  int h, w, n;
  cin >> h >> w >> n; 
  vector <pair <int, int>> a(n); 
  map <int, int> idRow, idCol; 
  vector <int> saveRow, saveCol; 
  for (int i = 0; i < n; i++) {
    cin >> a[i].first >> a[i].second;
    saveRow.push_back(a[i].first);
    saveCol.push_back(a[i].second);  
  }
  sort(saveRow.begin(), saveRow.end());
  sort(saveCol.begin(), saveCol.end());
  for (int i = 0; i < n; i++) {
    if (idRow.find(saveRow[i]) != idRow.end()) {
      continue;
    }
    int id = (int) idRow.size(); 
    idRow[saveRow[i]] = id + 1; 
  }
  for (int i = 0; i < n; i++) {
    if (idCol.find(saveCol[i]) != idCol.end()) {
      continue;
    }
    int id = (int) idCol.size(); 
    idCol[saveCol[i]] = id + 1; 
  }
  for (int i = 0; i < n; i++) {
    cout << idRow[a[i].first] << ' ' << idCol[a[i].second] << endl;
  }
  return 0; 
}
