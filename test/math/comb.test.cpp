// competitive-verifier: STANDALONE
// パスカルの三角形、逆元の定義、割り算による計算と比較する
#include "../../math/comb.cpp"

int main() {
    const int N = 500;
    vector c(N + 1, vector<mint>(N + 2));
    for (int n = 0; n <= N; n++) for (int k = 0; k <= n; k++) c[n][k] = k == 0 ? mint(1) : c[n - 1][k - 1] + c[n - 1][k];
    // n の大きい順に呼んでも、テーブルが正しく伸びること
    for (int n = N; n >= 0; n--) for (int k = 0; k <= n + 1; k++) if (comb(n, k) != c[n][k]) return 1;
    if (comb(5, -1) != 0 || comb(-1, 0) != 0 || comb(-1, -1) != 0) return 1;

    for (int i = 1; i <= 200000; i++) {
        if (invs(i) * i != 1 || invs[i] != invs(i)) return 1;
        if (facts(i) != facts(i - 1) * i || facts(i) * ifacts(i) != 1) return 1;
    }
    mt19937 rng(20261226);
    for (int t = 0; t < 100; t++) {
        int n = rng() % 1000001, k = rng() % 50;
        mint a = 1, b = 1;
        for (int i = 0; i < k; i++) a *= n - i, b *= i + 1;
        if (comb(n, k) != a / b) return 1;
    }
}
