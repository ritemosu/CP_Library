---
title: 多倍長整数 (Boost)
documentation_of: //multiprecision/multiprecision.cpp
---

## 概要

Boost の `cpp_int` を使うためのメモです。`long long` や `__int128_t` に収まらない整数を、普通の整数と同じ書き方で計算できます。

ファイルは全行コメントアウトしてあるので、使うときにコメントを外して貼り付けます。

## 使い方

| 操作 | 書き方 |
|---|---|
| 四則演算・余り・比較 | `+ - * / %`、`<` など、`int` と同じ |
| 入出力 | `cin >> a`、`cout << a` |
| 文字列から作る | `Bint a("123456789012345678901234567890")` |
| 文字列にする | `a.str()` |
| `long long` にする | `a.convert_to<long long>()` |
| べき乗 | `mp::pow(a, 100)` |
| 最大公約数 | `mp::gcd(a, b)` |

## 注意点

- Boost が必要です。AtCoder では使えますが、使えないジャッジもあります。
- `long long` よりかなり遅いので、桁数や計算回数が多いときは向きません。
- 計算式をそのまま `auto` で受けると、`Bint` ではない途中の型になります。`Bint c = a * b;` のように型を書きます。
- $10^{38}$ くらいまでなら、`__int128_t` のほうが速いです。

## 使用例

```cpp
#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_int.hpp>
using namespace std;
namespace mp = boost::multiprecision;
using Bint = mp::cpp_int;

int main() {
    Bint a("100000000000000000000");       // 10^20
    Bint b = a * a + 1;
    cout << b << endl;                     // 10000000000000000000000000000000000000001
    cout << b % 7 << endl;                 // 5
    cout << b.str().size() << endl;        // 41
    cout << mp::pow(Bint(2), 100) << endl; // 1267650600228229401496703205376
}
```
