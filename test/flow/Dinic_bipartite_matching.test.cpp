// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/bipartitematching
#include "../../flow/Dinic.cpp"
flow f; // 配列が大きいのでグローバルに置く

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int L, R, m; cin >> L >> R >> m;
    int s = L + R, t = s + 1;
    for (int i = 0; i < L; i++) f.add_edge(s, i, 1);
    for (int i = 0; i < R; i++) f.add_edge(L + i, t, 1);
    while (m--) {
        int a, b; cin >> a >> b;
        f.add_edge(a, L + b, 1);
    }
    cout << f.max_flow(s, t) << '\n';
    // 左から右への辺のうち、容量が 0 になったものがマッチング
    for (int i = 0; i < L; i++) for (auto& e : f.G[i]) {
        if (e.to != s && e.cap == 0) cout << i << ' ' << e.to - L << '\n';
    }
}
