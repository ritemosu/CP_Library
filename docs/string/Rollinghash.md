---
title: ローリングハッシュ
documentation_of: //string/Rollinghash.hpp
---

## 概要

文字列の前処理をしておくと、部分文字列どうしが等しいかを $O(1)$ で判定できます。

**こんなときに使う**

- 部分文字列の一致判定がたくさん必要
- 二分探索と組み合わせて、最長共通接頭辞（LCP）を求める
- 逆順の文字列と比べて、回文かどうかを判定する

## 使い方

$N$ は文字列の長さです。

| 操作 | 内容 | 計算量 |
|---|---|---|
| `Rollinghash rh(s)` | 前処理 | $O(N)$ |
| `rh.get(l, r)` | 部分文字列 $[l, r)$ のハッシュ値（`long long`） | $O(1)$ |

ハッシュ値が等しければ、文字列も等しいとみなします。別々の `Rollinghash` どうしでも比較できます。

## 注意点

- 添字は 0-indexed、区間は半開区間 $[l, r)$ です。範囲外のチェックはしていません。
- 違う文字列のハッシュ値がたまたま一致する可能性はあります。mod が $2^{61} - 1$ と大きいので、普通は気にしなくて大丈夫です。
- 基数 `BASE` は固定です。Codeforces のように他人のコードを攻撃できるコンテストでは、乱数にしたほうが安全です。
- `BASE` と `MOD` という名前をグローバルで使います。自分のコードの定数と重ならないようにします。

## 使用例

```cpp
#include "string/Rollinghash.hpp"

int main() {
    string s = "abracadabra";
    Rollinghash rh(s);

    cout << (rh.get(0, 4) == rh.get(7, 11)) << endl; // 1  (どちらも abra)
    cout << (rh.get(0, 3) == rh.get(1, 4)) << endl;  // 0  (abr と bra)

    // 別の文字列との比較
    Rollinghash t("cad");
    cout << (rh.get(4, 7) == t.get(0, 3)) << endl;   // 1

    // s[0..] と s[7..] の LCP を二分探索
    int ok = 0, ng = 11 - 7 + 1;
    while (ng - ok > 1) {
        int m = (ok + ng) / 2;
        (rh.get(0, m) == rh.get(7, 7 + m) ? ok : ng) = m;
    }
    cout << ok << endl; // 4
}
```

## 仕組み

文字列を「`BASE` 進法の数」とみなして、mod を取ります。先頭から $i$ 文字のハッシュを $h_i$ とすると、次のようになります。

$$
h_{i+1} = h_i \times \mathrm{BASE} + s_i
$$

$[l, r)$ の値は、$h_r$ から「前の $l$ 文字分」を引いたものです。桁をそろえるために $\mathrm{BASE}^{r-l}$ を掛けます。

$$
\mathrm{get}(l, r) = h_r - h_l \times \mathrm{BASE}^{r-l}
$$

mod が約 $2^{61}$ なので、掛け算の途中は `long long` に収まりません。そのため `__int128_t` で計算しています。
