// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/sort_points_by_argument
#include "../../geom/arg_sort.cpp"

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n; cin >> n;
    vector<P> ps; int zero = 0;
    for (int i = 0; i < n; i++) {
        P p; cin >> p;
        if (p.x == 0 && p.y == 0) zero++; // 原点は比較できないので別に扱う
        else ps.push_back(p);
    }
    sort(ps.begin(), ps.end());
    // この問題は (-180, 180] の順なので、y < 0 の点を先に出力する
    for (auto& p : ps) if (p.y < 0) cout << p << '\n';
    while (zero--) cout << "0 0\n";
    for (auto& p : ps) if (p.y >= 0) cout << p << '\n';
}
