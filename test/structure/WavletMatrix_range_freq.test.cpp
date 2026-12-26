// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_frequency
#include "../../structure/WavletMatrix.hpp"

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, q; cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    WaveletMatrix wm(a);
    while (q--) {
        int l, r, x; cin >> l >> r >> x;
        cout << wm.range_freq(l, r, x, x + 1) << '\n';
    }
}
