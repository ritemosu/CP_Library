// competitive-verifier: STANDALONE
// 全メソッドを試し割りと比較する
#include "../../math/Eratosthenes.cpp"

int main() {
    auto prime = [](long long x) {
        if (x < 2) return false;
        for (long long i = 2; i * i <= x; i++) if (x % i == 0) return false;
        return true;
    };
    vector<int> ps;
    for (int x = 0; x <= 1000000; x++) {
        if (Sieve.is_prime(x) != prime(x)) return 1;
        if (Sieve.is_prime(x)) ps.push_back(x);
    }
    if (ps != Sieve.primes) return 1;

    mt19937_64 rng(20261226);
    vector<long long> xs;
    for (int x = 1; x <= 3000; x++) xs.push_back(x);
    for (int i = 0; i < 100; i++) xs.push_back(rng() % 1000000000000 + 1);
    // 上限 10^12 付近、大きい素数、大きい素数の2乗
    for (long long x : {1000000000000LL, 999999999989LL, 999983LL * 999983, 963761198400LL}) xs.push_back(x);
    for (long long x : xs) {
        long long y = 1, last = 1;
        for (auto [p, e] : Sieve.fact(x)) {
            if (p <= last || !prime(p) || e < 1) return 1;
            last = p;
            while (e--) y *= p;
        }
        if (x != y) return 1;
        if (x <= INT_MAX) {
            auto a = Sieve.fact(x); auto b = Sieve.fact((int)x);
            if (!equal(a.begin(), a.end(), b.begin(), b.end(), [](auto p, auto q) { return p.first == q.first && p.second == q.second; })) return 1;
        }
        auto d = Sieve.divisors_slow(x);
        if (x <= 3000) {
            vector<long long> brute;
            for (int i = 1; i <= x; i++) if (x % i == 0) brute.push_back(i);
            if (d != brute) return 1;
        }
        if (d != Sieve.divisors(x) || (long long)d.size() != Sieve.divisors_cnt(x)) return 1;
    }
}
