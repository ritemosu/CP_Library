---
title: 最大流 (Dinic 法・vector 版)
documentation_of: //flow/Ford-Fulkerson.cpp
---

## 概要

有向グラフの $s$ から $t$ への最大流を求めます。

ファイル名は Ford-Fulkerson ですが、今の中身は BFS で距離を付けてから流す **Dinic 法**です。[Dinic.cpp](./Dinic.cpp) とは、頂点数をコンストラクタで渡す点だけが違います。

**こんなときに使う**

- 小さいグラフの最大流を何度も解く
- `main` の中で宣言したい

## 使い方

$V$ は頂点数、$E$ は辺の数です。

| 操作 | 内容 | 計算量 |
|---|---|---|
| `Flow f(n)` | `n` 頂点で初期化 | $O(V)$ |
| `f.add_edge(from, to, cap)` | 容量 `cap` の**有向辺**を追加 | $O(1)$ |
| `f.max_flow(s, t)` | 最大流（`long long`） | $O(V^2E)$ |

ファイル内のコメントにある $O(FE)$ は、元の Ford-Fulkerson 法の計算量です（$F$ は最大流の値）。

## 注意点

- 頂点は 0-indexed です。超頂点（$s$, $t$）の分も `n` に含めます。
- 辺の容量は `int` です。無向辺は、両向きに `add_edge` を 1 回ずつ呼びます。
- `max_flow` を呼ぶと容量が減ります。同じグラフを解き直すときは、作り直しが必要です。
- 構造体の名前は `Flow`（大文字）です。`Dinic.cpp` の `flow` とは、`edge` の定義が重なるので同時に include できません。

## 使用例

```cpp
#include "flow/Ford-Fulkerson.cpp"

int main() {
    Flow f(4);
    f.add_edge(0, 1, 2);
    f.add_edge(0, 2, 1);
    f.add_edge(1, 2, 1);
    f.add_edge(1, 3, 1);
    f.add_edge(2, 3, 2);
    cout << f.max_flow(0, 3) << endl; // 3
}
```

## 仕組み

[Dinic.cpp のページ](./Dinic.cpp)と同じです。

元の Ford-Fulkerson 法は、BFS をせずに DFS だけで $t$ への道を探し、見つかるたびに流します。1 回の DFS が $O(E)$ で、最悪だと流量が 1 ずつしか増えないので、$O(FE)$ になります。
