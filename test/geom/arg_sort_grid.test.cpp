// competitive-verifier: STANDALONE
// 格子点の全組で、atan2l による偏角の比較と一致するか確認する
#include "../../geom/arg_sort.cpp"

int main() {
    vector<P> ps;
    for (int x = -7; x <= 7; x++) for (int y = -7; y <= 7; y++) if (x || y) ps.emplace_back(x, y);
    auto arg = [](const P& p) {
        long double a = atan2l(p.y, p.x);
        return a < 0 ? a + 2 * acosl(-1) : a; // [0, 360)
    };
    for (auto& a : ps) for (auto& b : ps) {
        long double d = arg(a) - arg(b);
        if ((a < b) != (d < -1e-9)) return 1;
        if (a.same_dir(b) != (fabsl(d) < 1e-9)) return 1;
    }
}
