// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound
#include "../../structure/WavletMatrix.hpp"

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, q; cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    WaveletMatrix wm(a);
    while (q--) {
        // x 以下の個数と総和 = x+1 未満の個数と総和
        int l, r, x; cin >> l >> r >> x;
        cout << wm.count_less(l, r, x + 1) << ' ' << wm.sum(l, r, x + 1) << '\n';
    }
}
