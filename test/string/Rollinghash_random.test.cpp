// competitive-verifier: STANDALONE
// 2つの文字列の全部分文字列で、ハッシュの一致と文字列の一致を比較する
#include "../../string/Rollinghash.hpp"

int main() {
    mt19937 rng(20261226);
    for (int t = 0; t < 200; t++) {
        string s(1 + rng() % 12, 'a'), u(1 + rng() % 12, 'a');
        for (char& c : s) c += rng() % 2;
        for (char& c : u) c += rng() % 2;
        Rollinghash a(s), b(u);
        for (int l = 0; l <= (int)s.size(); l++) for (int r = l; r <= (int)s.size(); r++)
            for (int x = 0; x <= (int)u.size(); x++) for (int y = x; y <= (int)u.size(); y++)
                if ((a.get(l, r) == b.get(x, y)) != (s.substr(l, r - l) == u.substr(x, y - x))) return 1;
    }
}
