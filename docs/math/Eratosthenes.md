---
title: エラトステネスの篩・素因数分解・約数列挙
documentation_of: //math/Eratosthenes.cpp
---

## 概要

$n$ 以下の素数を列挙します。その素数表を使って、素数判定・素因数分解・約数列挙もできます。

ファイルの最後で $n = 10^6$ の実体 `Sieve` を作っているので、include すればすぐ使えます。

## 使い方

$n$ は篩の上限です（初期設定は $10^6$）。

| 操作 | 内容 | 計算量 |
|---|---|---|
| 構築 | $n$ 以下の素数を列挙 | $O(n \log \log n)$ |
| `Sieve.primes` | 素数の一覧（昇順、`vector<int>`） | |
| `Sieve.is_prime(x)` | 素数判定（$0 \le x \le n$） | $O(1)$ |
| `Sieve.fact(x)` | 素因数分解。`{素因数, 指数}` の列 | $O(\sqrt{x} / \log x)$ |
| `Sieve.divisors(x)` | 約数の一覧（昇順） | `fact` + $O(d \log d)$ |
| `Sieve.divisors_cnt(x)` | 約数の個数 | `fact` と同じ |
| `Sieve.divisors_slow(x)` | 約数の一覧（素数表を使わない） | $O(\sqrt{x})$ |

$d$ は約数の個数です。

## 注意点

- `is_prime(x)` は $x \le n$ だけです。範囲外を渡すと、配列の外を読みます。
- `fact`、`divisors`、`divisors_cnt` が正しいのは **$x \le n^2$** までです。初期設定なら $x \le 10^{12}$ です。それより大きいと、素数でない数が素因数として残ることがあります。
- $x$ は 1 以上とします。`fact(1)` は空の列を返します。
- `fact` は、`int` を渡すと `pair<int,int>`、`long long` を渡すと `pair<long long,long long>` の列を返します。
- `Sieve` は型名と変数名が同じです。上限の違うものを作るときは、`struct Sieve small(1000);` のように `struct` を付けます。

## 使用例

```cpp
#include "math/Eratosthenes.cpp"

int main() {
    cout << Sieve.primes.size() << endl;         // 78498 (10^6 以下の素数の個数)
    cout << Sieve.is_prime(999983) << endl;      // 1

    // 360 = 2^3 * 3^2 * 5
    for (auto [p, e] : Sieve.fact(360)) cout << p << "^" << e << " ";
    cout << endl;                                // 2^3 3^2 5^1

    for (long long d : Sieve.divisors(12)) cout << d << " ";
    cout << endl;                                // 1 2 3 4 6 12

    cout << Sieve.divisors_cnt(1000000000000LL) << endl; // 169
}
```

## 仕組み

**篩**: 2 から順に見て、消えていない数は素数です。素数 $i$ が見つかったら、$i^2$ 以上の $i$ の倍数を消します。$i^2$ より小さい倍数は、もっと小さい素数で消えています。

**素因数分解**: $\sqrt{x}$ 以下の素数で順に割ります。最後に 1 でない数が残れば、それは $\sqrt{x}$ より大きい素因数で、多くても 1 個です。$\sqrt{x}$ 以下の素数がすべて必要なので、$x \le n^2$ という条件が付きます。

**約数列挙**: 約数は、各素因数を何回使うかの組み合わせです。`{1}` から始めて、素因数 $p$ ごとに、今ある約数へ $p, p^2, \dots$ を掛けたものを追加していきます。
