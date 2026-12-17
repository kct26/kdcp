#include <bits/stdc++.h>
using namespace std; 
deque <int> mydeque; 
long long sum = 0LL; 
int numQueries; 
int main () {
  int numTest;
  cin >> numTest;
  for (int testCase = 0; testCase < numTest; testCase++) {
    cin >> numQueries;
    while (mydeque.empty() == false) {
      mydeque.pop_back(); 
    }
    sum = 0LL;   
    long long sumValue = 0LL; 
    bool isReverse = false; 
    for (int query = 0; query < numQueries; query++) {
      int type;
      cin >> type; 
      if (type == 3) {
        int value;
        cin >> value;
        sumValue += value;  
        int sz = (int) mydeque.size(); 
        sum += (long long) (sz + 1) * value; 
        if (isReverse == false) {
          mydeque.push_back(value); 
        }
        else {
          mydeque.push_front(value); 
        }
        cout << sum << endl; 
      }
      else if (type == 2) {
        int sz = (int) mydeque.size();
        sum = (long long) (sz + 1) * sumValue - sum;
        isReverse = !isReverse;
        cout << sum << endl;  
      }
      else {
        if (isReverse == false) {
          int sz = (int) mydeque.size(); 
          int element = mydeque.back();
          sum -= (long long) sz * element;
          sum += sumValue - element;   
          mydeque.pop_back();
          mydeque.push_front(element);
          sum += element;  
        }
        else {
          int sz = (int) mydeque.size();
          int element = mydeque.front();
          sum -= (long long) sz * element;
          sum += sumValue - element;
          mydeque.pop_front();
          mydeque.push_back(element);
          sum += element;      
        }
        cout << sum << endl;
      }
    }
  }
  return 0; 
}
