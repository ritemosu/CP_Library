template<class T> struct V {
    T x, y;

    V() : x(0), y(0) {}
    V(T x, T y) : x(x), y(y) {}

    V operator+(V v) const { return V(x + v.x, y + v.y); }
    V& operator+=(V v) { x += v.x; y += v.y; return *this; }
    V operator-(V v) const { return V(x - v.x, y - v.y); }
    V& operator-=(V v) { x -= v.x; y -= v.y; return *this; }
    V operator*(T k) const { return V(x * k, y * k); }   // 数倍（V * 数 の順のみ）
    V& operator*=(T k) { x *= k; y *= k; return *this; }

    T dot(V v) const { return x * v.x + y * v.y; }     // 内積: 前か後ろか（符号）
    T cross(V v) const { return x * v.y - y * v.x; }   // 外積: 符号付き平行四辺形の面積

    T norm2() const { return x * x + y * y; }          // 長さの2乗
    double norm() const { return sqrt(norm2()); }      // 長さ
};

template<class T>
istream& operator>>(istream& is, V<T>& v) {
    is >> v.x >> v.y;
    return is;
}

template<class T>
ostream& operator<<(ostream& os, const V<T>& v) {
    os << v.x << " " << v.y;
    return os;
}

const double GEO_EPS = 1e-9;

// s から t へ割合 p だけ進んだ点（p=0 で s、p=1 で t）
V<double> divpoint(V<double> s, V<double> t, double p) {
    return s + (t - s) * p;
}

// ===================== 三分探索 =====================
// [l, r] で f が最小になる x を返す（f は谷が1つであること）
// 大きい方の外側を捨てる
template<class F>
double ternary_min(double l, double r, F f, int iter = 60) {
    for (int i = 0; i < iter; i++) {
        double c1 = (2 * l + r) / 3, c2 = (l + 2 * r) / 3;
        if (f(c1) < f(c2)) r = c2; else l = c1;
    }
    return l;
}
