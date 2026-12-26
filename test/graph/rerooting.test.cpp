// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/tree_path_composite_sum
#include <iostream>
#include "../../graph/rerooting.hpp"

const long long mod = 998244353;
struct T { long long sum, cnt; };           // 値の総和, 頂点数
using W = pair<long long, long long>;       // 辺の一次関数 bx + c

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n; cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    ReRooting<T, W> dp(n,
        [](T x, T y) { return T{(x.sum + y.sum) % mod, x.cnt + y.cnt}; },
        [&](T x, int v) { return T{(x.sum + a[v]) % mod, x.cnt + 1}; },
        [](T x, W w) { return T{(w.first * x.sum + w.second * x.cnt) % mod, x.cnt}; },
        T{0, 0});
    for (int i = 0; i < n - 1; i++) {
        int u, v; W w; cin >> u >> v >> w.first >> w.second;
        dp.add(u, v, w);
    }
    dp.init();
    for (int i = 0; i < n; i++) cout << dp.query(i).sum << " \n"[i == n - 1];
}
