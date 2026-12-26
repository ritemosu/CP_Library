// competitive-verifier: STANDALONE
// 小さい有向グラフで、最大流 = 最小カット（全探索）を確認する
#include "../../flow/Dinic.cpp"
flow f; // 配列が大きいのでグローバルに置く
int main() {
    mt19937 rng(20261226);
    for (int t = 0; t < 400; t++) {
        int n = 2 + rng() % 6, m = rng() % 16;
        int mx = t % 2 ? 10 : 2000000000; // 合計が int を超える場合も確認
        for (int i = 0; i < n; i++) f.G[i].clear();
    
        vector<array<int, 3>> es;
        while (m--) {
            int u = rng() % n, v = rng() % n, c = rng() % (mx + 1u);
            f.add_edge(u, v, c); es.push_back({u, v, c});
        }
        long long cut = LLONG_MAX;
        for (int s = 0; s < 1 << n; s++) if ((s & 1) && !(s >> (n - 1) & 1)) {
            long long c = 0;
            for (auto [u, v, w] : es) if ((s >> u & 1) && !(s >> v & 1)) c += w;
            cut = min(cut, c);
        }
        if (f.max_flow(0, n - 1) != cut) return 1;
    }
}
