// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/range_kth_smallest
#include "../../structure/WavletMatrix.hpp"

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, q; cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    WaveletMatrix wm(a);
    while (q--) {
        int l, r, k; cin >> l >> r >> k;
        cout << wm.kth_smallest(l, r, k) << '\n';
    }
}
