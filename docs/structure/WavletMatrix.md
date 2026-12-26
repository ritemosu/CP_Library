---
title: Wavelet Matrix
documentation_of: //structure/WavletMatrix.hpp
---

## 概要

変更のない配列に対して、「区間 $[l, r)$ の中で $k$ 番目に小さい値」「区間 $[l, r)$ にある $x$ 未満の値の個数・総和」などを高速に答えるデータ構造です。

**こんなときに使う**

- 配列の更新がなく、区間と値の範囲を同時に指定するクエリがたくさん来る
- クエリに順番に（オンラインで）答える必要がある

## 使い方

`N` は配列の長さ、`H` は最大値のビット数（$10^9$ なら 30）です。

| 操作 | 内容 | 計算量 |
|---|---|---|
| `WaveletMatrix wm(A)` | `vector<int> A` から構築 | $O(NH)$ |
| `kth_smallest(l, r, k)` | `k` 番目に小さい値 | $O(H)$ |
| `kth_largest(l, r, k)` | `k` 番目に大きい値 | $O(H)$ |
| `count_less(l, r, x)` | `x` 未満の個数 | $O(H)$ |
| `range_freq(l, r, lower, upper)` | `lower` 以上 `upper` 未満の個数 | $O(H)$ |
| `sum(l, r, x)` | `x` 未満の値の総和（`long long`） | $O(H)$ |
| `prev_value(l, r, upper)` | `upper` **未満**の最大値（`optional<int>`） | $O(H)$ |
| `next_value(l, r, lower)` | `lower` **以上**の最小値（`optional<int>`） | $O(H)$ |

メモリは $O(NH)$ です。累積和を `long long` で全段持つため、$N = 2 \times 10^5$、値が $10^9$ 以下なら約 50 MB 使います。

## 注意点

- 添字は 0-indexed、区間は半開区間 $[l, r)$ です。`k` も **0-indexed** なので、最小値は `k = 0` です。
- 値は **0 以上の `int`** だけです。負の値や `int` に収まらない値は、先に座標圧縮します。その場合、`sum` は圧縮後の値の和になります。
- `prev_value` と `next_value` は、該当する値がなければ `nullopt` を返します。
- 「`x` 以下」は `x + 1` を渡します。`x` が `INT_MAX` だと桁あふれします。
- `sum` には区間の `assert` がないので、範囲外を渡しても検出されません。

## 使用例

```cpp
#include "structure/WavletMatrix.hpp"

int main() {
    vector<int> A = {3, 1, 4, 1, 5, 9, 2, 6};
    WaveletMatrix wm(A);

    // 区間 [1, 6) = {1, 4, 1, 5, 9}
    cout << wm.kth_smallest(1, 6, 2) << endl;   // 4
    cout << wm.kth_largest(1, 6, 0) << endl;    // 9
    cout << wm.count_less(1, 6, 5) << endl;     // 3  (1, 4, 1)
    cout << wm.range_freq(1, 6, 4, 9) << endl;  // 2  (4, 5)
    cout << wm.sum(1, 6, 5) << endl;            // 6  (1 + 4 + 1)

    if (auto v = wm.prev_value(1, 6, 4)) cout << *v << endl;  // 1
    if (auto v = wm.next_value(1, 6, 6)) cout << *v << endl;  // 9
}
```

## 仕組み

1. 値を 2 進数で見て、上のビットから順に処理します。
2. 各段で、そのビットが 0 の要素を左、1 の要素を右に、順番を保ったまま寄せます。
3. 元の区間 $[l, r)$ は、次の段で「0 の区間」と「1 の区間」に分かれます。行き先は、ビット列の先頭から何個 1 があるか（`rank`）だけで計算できます。

`kth_smallest` では、0 の区間の要素数が `k` より多ければ 0 側へ、そうでなければその個数を `k` から引いて 1 側へ進みます。`count_less` と `sum` では、`x` のビットが 1 の段で、0 側の要素がすべて `x` 未満だと確定するので、その個数や総和を足して 1 側へ進みます。

`rank` は 64 個ごとの累積和と `popcount` を使うので $O(1)$ です。
