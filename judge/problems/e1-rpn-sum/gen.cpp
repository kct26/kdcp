#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int numbers = big ? 100000 : rnd(1, 5);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: random order, 1: all numbers first then all '+', 2: '+' as early as possible
        long long lim = big || shape == 0 ? 1000000000 : 9;
        vector<string> tok;
        int pushed = 0, plus = 0, depth = 0;
        while (pushed < numbers || plus < numbers - 1) {
            bool canPlus = depth >= 2, canNum = pushed < numbers;
            bool doPlus = canPlus && (!canNum || (shape == 2) || (shape == 0 && rnd(0, 1)));
            if (shape == 1) doPlus = !canNum;
            if (doPlus) { tok.push_back("+"); plus++; depth--; }
            else { tok.push_back(to_string(rnd(0, lim))); pushed++; depth++; }
        }
        cout << tok.size() << '\n';
        for (size_t i = 0; i < tok.size(); i++) cout << tok[i] << " \n"[i + 1 == tok.size()];
    }
}
