// competitive-verifier: STANDALONE
// 各頂点からの最長距離を、全点対距離と比較する
#include <random>
#include "../../graph/rerooting.hpp"

int main() {
    mt19937 rng(20261226);
    using ll = long long;
    for (int t = 0; t < 2000; t++) {
        int n = 1 + rng() % 9;
        ReRooting<ll> dp(n, [](ll a, ll b) { return max(a, b); }, [](ll x, int) { return x; },
                         [](ll x, ll w) { return x + w; }, 0LL);
        vector<vector<ll>> d(n, vector<ll>(n, 1e18));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int v = 1; v < n; v++) {
            int p = rng() % v; ll w = rng() % 10;
            dp.add(p, v, w); d[p][v] = d[v][p] = w;
        }
        dp.init();
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int v = 0; v < n; v++) {
            ll mx = 0;
            for (ll x : d[v]) mx = max(mx, x);
            if (dp.query(v) != mx) return 1;
        }
    }
}
