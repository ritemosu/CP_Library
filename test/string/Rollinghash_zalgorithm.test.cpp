// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/zalgorithm
#include "../../string/Rollinghash.hpp"

int main() {
    string s; cin >> s;
    int n = s.size();
    Rollinghash rh(s);
    for (int i = 0; i < n; i++) {
        // s と s[i, n) の最長共通接頭辞を二分探索
        int ok = 0, ng = n - i + 1;
        while (ng - ok > 1) {
            int m = (ok + ng) / 2;
            (rh.get(0, m) == rh.get(i, i + m) ? ok : ng) = m;
        }
        cout << ok << " \n"[i == n - 1];
    }
}
