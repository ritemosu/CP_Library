---
title: 全方位木 DP
documentation_of: //graph/rerooting.hpp
---

## 概要

「頂点 $v$ を根にしたときの木 DP の答え」を、すべての $v$ について合計 $O(N)$ 回の演算で求めます。

**こんなときに使う**

- 各頂点から最も遠い頂点までの距離
- 各頂点から全頂点への距離の和
- 「すべての頂点について、そこを根にした答えを出せ」という問題

## 使い方

型 `T` は DP の値、`W` は辺の重み（省略すると `long long`）です。

| 操作 | 内容 | 計算量 |
|---|---|---|
| `ReRooting<T, W> dp(n, operate, putVertex, putEdge, identity)` | 初期化 | $O(N)$ |
| `dp.add(u, v, w)` | 辺を追加（`w` を省略すると 1） | $O(1)$ |
| `dp.init()` | 全頂点の答えを計算 | $O(N)$ |
| `dp.query(v)` | `v` を根にした答え | $O(1)$ |

渡す関数は次の 3 つです。

| 関数 | 役割 | 最長距離 | 距離の和 |
|---|---|---|---|
| `operate(T a, T b)` | 子の値どうしをまとめる | `max(a, b)` | 要素ごとの和 |
| `putVertex(T x, int v)` | 頂点 `v` を足す | `x` | 個数を +1 |
| `putEdge(T x, W w)` | 辺を通って隣へ渡す | `x + w` | 和に `w * 個数` を足す |
| `identity` | `operate` の単位元 | `0` | `{0, 0}` |

## 注意点

- 呼ぶ順番は、`add`（$N-1$ 本すべて）→ `init` → `query` です。`init` の前に `query` を呼ぶと `assert` で止まります。
- 頂点は 0-indexed で、グラフは連結な木とします。
- `operate` は結合則を満たし、`identity` がその単位元である必要があります。引き算のような逆の操作は不要です。
- 辺の重みは両向きで同じです。向きによって変わる値は、そのままでは扱えません。

## 使用例

```cpp
#include <iostream>
#include "graph/rerooting.hpp"

int main() {
    using ll = long long;
    // 0 --2-- 1 --3-- 2
    //         |
    //         4
    //         |
    //         3

    // 各頂点から最も遠い頂点までの距離
    ReRooting<ll> far(4,
        [](ll a, ll b) { return max(a, b); },
        [](ll x, int v) { return x; },
        [](ll x, ll w) { return x + w; }, 0);

    // 各頂点から全頂点への距離の和（first = 和, second = 頂点数）
    using T = pair<ll, ll>;
    ReRooting<T> sum(4,
        [](T a, T b) { return T(a.first + b.first, a.second + b.second); },
        [](T x, int v) { return T(x.first, x.second + 1); },
        [](T x, ll w) { return T(x.first + w * x.second, x.second); }, T(0, 0));

    for (auto [u, v, w] : vector<tuple<int, int, int>>{ {0, 1, 2}, {1, 2, 3}, {1, 3, 4}}) {
        far.add(u, v, w);
        sum.add(u, v, w);
    }
    far.init();
    sum.init();

    cout << far.query(0) << endl;        // 6  (0 -> 3)
    cout << far.query(1) << endl;        // 4  (1 -> 3)
    cout << sum.query(0).first << endl;  // 13 (2 + 5 + 6)
    cout << sum.query(1).first << endl;  // 9  (2 + 3 + 4)
}
```

## 仕組み

1. 頂点 0 を根にして、葉から根へ普通の木 DP をします。
2. 次に、根から葉へ「親の側を見たときの値」を配ります。
3. 頂点 $v$ から隣 $u$ へ配る値は、$v$ のまわりの値のうち **$u$ の方向だけを除いて**まとめたものです。左からの累積と右からの累積を用意しておくと、どの $u$ でもすぐに計算できます。

累積を使うので、次数の大きい頂点（スターグラフなど）があっても遅くなりません。
