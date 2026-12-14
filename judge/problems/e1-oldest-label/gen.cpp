#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }
int main(int argc, char** argv) {
    rng.seed(atoll(argv[1])); bool big = string(argv[2]) == "large";
    int T = big ? 1 : 10;
    cout << T << '\n';
    while (T--) {
        int q = big ? 200000 : rnd(1, 10);
        int shape = big ? atoi(argv[1]) % 3 : rnd(0, 2);
        // 0: few labels, random operations, 1: many labels, 2 (large): add everything first,
        // then remove the oldest elements, asking after each one (slow when scanning from the start)
        long long labels = shape == 0 ? 3 : (big ? 1000000 : 6);
        size_t head = 0;            // shape 2: pool[head..] are alive
        vector<long long> pool;   // labels of the living elements (any order; order of creation for shape 2)
        cout << q << '\n';
        for (int t = 0; t < q; t++) {
            int type;
            if (shape == 2 && big) type = t < q / 2 ? 1 : (t % 2 == 0 ? 3 : 2);
            else type = rnd(1, 3);
            if (type == 2 && pool.size() == head) type = rnd(0, 1) ? 1 : 3;
            if (type == 1) {
                long long c = shape == 2 && big ? -(long long)t : rnd(-labels, labels);
                pool.push_back(c);
                cout << "1 " << c << '\n';
            } else if (type == 2) {
                if (shape == 2 && big) {   // the oldest living element
                    cout << "2 " << pool[head++] << '\n';
                } else {
                    swap(pool[rnd(0, (long long)pool.size() - 1)], pool.back());
                    cout << "2 " << pool.back() << '\n';
                    pool.pop_back();
                }
            } else {
                cout << "3\n";
            }
        }
    }
}
