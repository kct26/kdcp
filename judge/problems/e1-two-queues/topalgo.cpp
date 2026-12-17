#include <bits/stdc++.h>
using namespace std;
int main() {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    int n;
    cin >> n;
    queue <pair <int, int>> queueA, queueB;
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x; 
      queueA.push(make_pair(x, i + 1)); 
    }   
    while (queueA.empty() == false || queueB.empty() == false) {
      pair <int, int> element; 
      if (queueA.empty() == false) {
        element = queueA.front();
        queueA.pop(); 
      }
      else {
        element = queueB.front();
        queueB.pop(); 
      }
      if (element.first == 1) {
        cout << element.second << ' ';
        continue;  
      }
      if (element.first % 2 == 0) {
        queueB.push(make_pair(element.first / 2, element.second));
      }
      else {
        queueA.push(make_pair(element.first - 1, element.second)); 
      }
    }
    cout << endl;
  }
  return 0;
}
