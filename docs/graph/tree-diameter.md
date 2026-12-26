---
title: 木の直径
documentation_of: //graph/tree-diameter.hpp
---

## 概要

木の中で最も離れた 2 頂点間の距離（直径）と、その間のパスを求めます。辺の重みなし・ありの両方に対応しています。

**こんなときに使う**

- 木の中で最も遠い 2 頂点を知りたい
- 木の中心を知りたい
- 各頂点から最も遠い頂点を知りたい（必ず直径の端点のどちらかになる）

## 使い方

| 操作 | 引数 `g` の型 | 戻り値 |
|---|---|---|
| `tree_diameter(g, ord)` | `vector<vector<int>>` | `pair<int, vector<int>>` |
| `tree_diameter(g, ord)` | `vector<vector<pair<int, long long>>>` | `pair<long long, vector<int>>` |

戻り値は `{直径の長さ, 端点から端点までの頂点列}` です。計算量は $O(N)$ です。

`ord` は、最も遠い頂点が複数あるときの端点の選び方です。

- `0`（省略時）: 番号が最小のもの
- `0` 以外: 番号が最大のもの

## 注意点

- 頂点は 0-indexed で、グラフは連結な木とします（$N \ge 1$）。
- 辺は両向きに入れておきます。
- 重みは **0 以上**です。負の重みがあると正しく動きません。
- 重み付き版の辺は `{行き先, 重み}` の順で、重みの型は `long long` です。`pair<int, int>` では呼べません。
- 重みなし版では、パスの真ん中 `path[path.size() / 2]` が木の中心の 1 つです。

## 使用例

```cpp
#include "graph/tree-diameter.hpp"

int main() {
    // 0 - 1 - 2 - 3
    //     |
    //     4
    vector<vector<int>> g(5);
    for (auto [a, b] : vector<pair<int, int>>{ {0, 1}, {1, 2}, {2, 3}, {1, 4}}) {
        g[a].push_back(b);
        g[b].push_back(a);
    }

    auto [len, path] = tree_diameter(g);
    cout << len << endl;                                // 3
    cout << path.front() << " " << path.back() << endl; // 0 3
    cout << path[path.size() / 2] << endl;              // 2 (中心の1つ)

    // ord = 1 なら、番号の大きい 4 が端点に選ばれる
    auto [len2, path2] = tree_diameter(g, 1);
    cout << path2.front() << " " << path2.back() << endl; // 4 3
}
```

## 仕組み

1. 頂点 0 から最も遠い頂点 $a$ を探します。$a$ は必ず直径の端点になります。
2. $a$ から最も遠い頂点 $b$ を探します。$a$ と $b$ の距離が直径です。
3. 2 回目の探索で記録した「親」を $b$ からたどると、パスになります。

木では 2 頂点を結ぶ道が 1 本しかないので、重み付きでも BFS の順番のまま距離が正しく決まります。
