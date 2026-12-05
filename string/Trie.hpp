struct Trie{

    vector<map<char,int>> to; 
    vector<int> cnt;

    Trie(): to(1),cnt(1) {}

    void add(string_view s) {
        int v = 0;
        for (const char& c : s) {
            if (to[v].count(c) == 0) {
                int k = to.size();
                to.push_back(map<char,int>());
                cnt.push_back(0);
                to[v][c] = k;
            } 
            v = to[v][c];
            cnt[v]++;
        }
    }

    int find_lcp(string_view s) {
        int len = 0;
        int v   = 0;
        for (char c : s) {
            v = to[v][c];
            if (cnt[v] < 2) break;
            len++;
        } 
        return len;
    }
};
