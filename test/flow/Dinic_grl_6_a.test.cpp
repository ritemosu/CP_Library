// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/courses/library/5/GRL/6/GRL_6_A
#include "../../flow/Dinic.cpp"
flow f; // 配列が大きいのでグローバルに置く
int main() {
    int n, m; cin >> n >> m;

    while (m--) {
        int u, v, c; cin >> u >> v >> c;
        f.add_edge(u, v, c);
    }
    cout << f.max_flow(0, n - 1) << endl;
}
