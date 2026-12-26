// competitive-verifier: STANDALONE
// 追加と質問を混ぜて、愚直解と比較する（未追加の文字列での質問も含む）
#include "../../string/Trie.hpp"

int main() {
    mt19937 rng(20261226);
    for (int t = 0; t < 3000; t++) {
        Trie trie;
        vector<string> ss;
        for (int q = 0; q < 20; q++) {
            string s(rng() % 7, 'a');
            for (char& c : s) c += rng() % 3;
            if (rng() % 2) { trie.add(s); ss.push_back(s); }
            int ans = 0;
            for (int len = 1; len <= (int)s.size(); len++)
                if (count_if(ss.begin(), ss.end(), [&](auto& u) { return u.starts_with(s.substr(0, len)); }) >= 2) ans = len;
            if (trie.find_lcp(s) != ans) return 1;
        }
    }
}
