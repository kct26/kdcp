#include <bits/stdc++.h>
using namespace std;
int main () {
  int numTest;
  cin >> numTest;
  for (int testCase = 1; testCase <= numTest; testCase++) {
    string formula;
    cin >> formula; 
    stack <char> st; 
    for (int i = 0; i < (int) formula.size(); i++) {
      if ('a' <= formula[i] && formula[i] <= 'z') {
        cout << formula[i];
      }
      else if (formula[i] == ')') {
        cout << st.top(); 
        st.pop(); 
      }
      else if (formula[i] == '(') {
        continue; 
      }
      else {
        st.push(formula[i]); 
      }
    }
    cout << endl; 
  }
  return 0; 
}
