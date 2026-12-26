// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/tree_diameter
#include "../../graph/tree-diameter.hpp"

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n; cin >> n;
    vector<vector<pair<int, long long>>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int a, b; long long c; cin >> a >> b >> c;
        g[a].emplace_back(b, c);
        g[b].emplace_back(a, c);
    }
    auto [len, path] = tree_diameter(g);
    cout << len << ' ' << path.size() << '\n';
    for (int v : path) cout << v << ' ';
    cout << '\n';
}
