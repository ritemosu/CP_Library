// competitive-verifier: STANDALONE
// 全メソッドを、小さいランダムケースの全区間で愚直解と比較する
#include "../../structure/WavletMatrix.hpp"

void check(bool ok, const char* name) {
    if (!ok) { cerr << "mismatch: " << name << endl; exit(1); }
}

int main() {
    mt19937 rng(20261226);
    for (int t = 0; t < 1500; t++) {
        int n = rng() % 13;
        if (t % 100 == 0) n = 64 + rng() % 3 - 1; // 64bit の境界
        // 0 だけの配列、2冪の境界、int の上限付近も混ぜる
        int mx = array{0, 1, 7, 8, 20, INT_MAX - 1}[rng() % 6];
        vector<int> a(n);
        for (int& x : a) x = rng() % (unsigned(mx) + 1);
        WaveletMatrix wm(a);

        vector<int> xs = {0, 1, mx, mx + 1};
        for (int i = 0; i < 4; i++) xs.push_back(rng() % (unsigned(mx) + 1));

        for (int l = 0; l <= n; l++) for (int r = l; r <= n; r++) {
            vector<int> b(a.begin() + l, a.begin() + r);
            sort(b.begin(), b.end());
            int m = r - l;
            for (int k = 0; k < m; k++) {
                check(wm.kth_smallest(l, r, k) == b[k], "kth_smallest");
                check(wm.kth_largest(l, r, k) == b[m - 1 - k], "kth_largest");
            }
            for (int x : xs) {
                int c = lower_bound(b.begin(), b.end(), x) - b.begin();
                check(wm.count_less(l, r, x) == c, "count_less");
                check(wm.sum(l, r, x) == accumulate(b.begin(), b.begin() + c, 0LL), "sum");
                check(wm.prev_value(l, r, x) == (c ? optional<int>(b[c - 1]) : nullopt), "prev_value");
                check(wm.next_value(l, r, x) == (c < m ? optional<int>(b[c]) : nullopt), "next_value");
                for (int y : xs) if (x <= y) {
                    int d = lower_bound(b.begin(), b.end(), y) - b.begin();
                    check(wm.range_freq(l, r, x, y) == d - c, "range_freq");
                }
            }
        }
    }
}
