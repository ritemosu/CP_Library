// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/courses/library/6/NTL/1/NTL_1_A
#include "../../math/Eratosthenes.cpp"

int main() {
    int n; cin >> n;
    cout << n << ":";
    for (auto [p, e] : Sieve.fact(n)) while (e--) cout << " " << p;
    cout << endl;
}
