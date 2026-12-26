#pragma once
// GitHub Link
// https://github.com/ritemosu/CP_Library/blob/main/string/Trie.hpp

#include <bits/stdc++.h>
using namespace std;

struct Trie{

    vector<map<char,int>> to; 
    vector<int> cnt;

    Trie(): to(1),cnt(1) {}

    // 文字列 s を追加する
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

    // 追加した文字列のうち2個以上に共通する、s の接頭辞の最大長
    int find_lcp(string_view s) const {
        int len = 0;
        int v   = 0;
        for (char c : s) {
            auto it = to[v].find(c);
            if (it == to[v].end()) break;
            v = it->second;
            if (cnt[v] < 2) break;
            len++;
        } 
        return len;
    }
};
