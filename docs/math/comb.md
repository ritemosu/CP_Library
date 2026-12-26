---
title: 二項係数・階乗・逆元 (mod 998244353)
documentation_of: //math/comb.cpp
---

## 概要

$\binom{n}{k} \bmod 998244353$ を求めます。階乗とその逆元の表を、必要になったところまで自動で伸ばします。

AtCoder Library（ACL）の `modint998244353` を使います。

## 使い方

`mint` は `modint998244353` の別名です。

| 操作 | 内容 | 計算量 |
|---|---|---|
| `comb(n, k)` | $\binom{n}{k}$ | 表があれば $O(1)$ |
| `facts(i)` | $i!$ | 〃 |
| `ifacts(i)` | $1 / i!$ | 〃 |
| `invs(i)` | $1 / i$（$i \ge 1$） | 〃 |

表を $n$ まで伸ばすのに、合計で $O(n \log \mathrm{mod})$ かかります。`log` が付くのは、逆元を `pow` で求めているためです。

## 注意点

- ACL が必要です。手元では `-I` で ACL の場所を指定します。
- $n < 998244353$ とします。表の大きさが $n$ に比例するので、現実的には $10^7$ くらいまでです。
- $k < 0$ や $n < k$ のときは 0 を返します。
- `facts[i]` のように `[]` で読むと、表は伸びません。先に `()` で計算した範囲だけで使います。
- 答えを普通の整数にするには `.val()` を付けます。

## 使用例

```cpp
#include "math/comb.cpp"

int main() {
    cout << comb(5, 2).val() << endl;    // 10
    cout << comb(3, 5).val() << endl;    // 0
    cout << facts(10).val() << endl;     // 3628800
    cout << (invs(3) * 3).val() << endl; // 1

    // 重複組合せ: 3 種類から 5 個選ぶ
    cout << comb(5 + 3 - 1, 5).val() << endl; // 21
}
```

## 仕組み

$\binom{n}{k} = n! \times \frac{1}{k!} \times \frac{1}{(n-k)!}$ をそのまま計算します。mod の世界では割り算ができないので、代わりに逆元を掛けます。

**今の逆元の求め方**: フェルマーの小定理 $m^{p-1} \equiv 1$ から、$m^{p-2} \equiv 1/m$ です。

**コメントに残っている元の式** `-d[mod % n] * (mod / n)` は、次のように導けます。素数 $p$ を $n$ で割った商を $q$、余りを $r$ とします。

$$
p = qn + r \;\Rightarrow\; qn \equiv -r \;\Rightarrow\; \frac{1}{n} \equiv -\frac{q}{r} \pmod p
$$

$r < n$ なので、$1/r$ はすでに表にあります。`pow` が不要になり、1 個あたり $O(1)$ で求められます。

## 参考

- [snuke さんのライブラリ (atcoder/live_library)](https://github.com/atcoder/live_library/blob/master/comb.cpp)
- 解説放送: [1](https://youtu.be/8uowVvQ_-Mo?t=6002), [2](https://youtu.be/Tgd_zLfRZOQ?t=9928)
