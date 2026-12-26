// competitive-verifier: STANDALONE
// 重みなし・重み付きの両方を、全点対距離と比較する
#include "../../graph/tree-diameter.hpp"

int main() {
    mt19937 rng(20261226);
    for (int t = 0; t < 3000; t++) {
        int n = 1 + rng() % 9;
        vector<vector<int>> g(n);
        vector<vector<pair<int, long long>>> gw(n);
        vector d(n, vector<long long>(n, 1e18)), dw = d;
        for (int i = 0; i < n; i++) d[i][i] = dw[i][i] = 0;
        for (int v = 1; v < n; v++) {
            int p = rng() % v; long long w = rng() % 6;
            g[p].push_back(v); g[v].push_back(p);
            gw[p].emplace_back(v, w); gw[v].emplace_back(p, w);
            d[p][v] = d[v][p] = 1; dw[p][v] = dw[v][p] = w;
        }
        for (auto* e : {&d, &dw})
            for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
                (*e)[i][j] = min((*e)[i][j], (*e)[i][k] + (*e)[k][j]);

        auto check = [&](long long len, const vector<int>& path, const vector<vector<long long>>& e, int ord) {
            long long mx = 0, sum = 0;
            for (auto& r : e) mx = max(mx, *max_element(r.begin(), r.end()));
            for (int i = 0; i + 1 < (int)path.size(); i++) {
                if (d[path[i]][path[i + 1]] != 1) return false; // 隣接していること
                sum += e[path[i]][path[i + 1]];
            }
            if (len != mx || sum != mx) return false;
            // 端点 b は、a から最も遠い頂点のうち番号最小（最大）
            int b = path.front(), a = path.back();
            for (int v = 0; v < n; v++) if (e[a][v] == mx && (ord == 0 ? v < b : v > b)) return false;
            return true;
        };
        for (int ord : {0, 1}) {
            auto [l1, p1] = tree_diameter(g, ord);
            auto [l2, p2] = tree_diameter(gw, ord);
            if (!check(l1, p1, d, ord) || !check(l2, p2, dw, ord)) return 1;
        }
    }
}
