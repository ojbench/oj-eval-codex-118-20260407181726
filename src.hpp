#include <iostream>
#include <stdexcept>

// Exception as specified by the problem
struct divided_by_zero final : std::exception {
public:
    divided_by_zero()   = default;
    ~divided_by_zero()  = default;
    const char *what() const noexcept override { return "Divided by zero!"; }
};

template <typename _Tp>
static inline _Tp __gcd_abs(_Tp x, _Tp y) {
    if (x < _Tp()) x = -x;
    if (y < _Tp()) y = -y;
    while (y != _Tp()) {
        x %= y;
        _Tp t = x; x = y; y = t;
    }
    return x;
}

template <typename _Tp>
struct fraction {
private:
    _Tp num;
    _Tp den;

    inline void normalize() {
        // 0 => 0/1
        if (num == _Tp()) {
            den = _Tp(1);
            return;
        }
        // ensure denominator positive
        if (den < _Tp()) {
            num = -num;
            den = -den;
        }
        _Tp g = __gcd_abs<_Tp>(num, den);
        if (g != _Tp()) {
            num /= g;
            den /= g;
        }
    }

    static inline void mul_reduce(_Tp &a, _Tp &b, _Tp &c, _Tp &d) {
        // cross-cancel for multiplication to reduce overflow risk
        _Tp g1 = __gcd_abs<_Tp>(a, d);
        if (g1 != _Tp()) { a /= g1; d /= g1; }
        _Tp g2 = __gcd_abs<_Tp>(c, b);
        if (g2 != _Tp()) { c /= g2; b /= g2; }
    }

public:
    // constructors
    fraction() : num(_Tp()), den(_Tp(1)) {}
    fraction(_Tp x) : num(x), den(_Tp(1)) { normalize(); }
    fraction(_Tp x, _Tp y) : num(x), den(y) { normalize(); }

    // arithmetic
    fraction operator + (const fraction &o) const {
        fraction r;
        _Tp g = __gcd_abs<_Tp>(den, o.den);
        r.num = num * (o.den / g) + o.num * (den / g);
        r.den = (den / g) * o.den;
        r.normalize();
        return r;
    }
    fraction operator - (const fraction &o) const {
        fraction r;
        _Tp g = __gcd_abs<_Tp>(den, o.den);
        r.num = num * (o.den / g) - o.num * (den / g);
        r.den = (den / g) * o.den;
        r.normalize();
        return r;
    }
    fraction operator * (const fraction &o) const {
        fraction r;
        _Tp a = num, b = den, c = o.num, d = o.den;
        mul_reduce(a, b, c, d);
        r.num = a * c;
        r.den = b * d;
        r.normalize();
        return r;
    }
    fraction operator / (const fraction &o) const {
        if (o.num == _Tp()) throw divided_by_zero();
        fraction r;
        _Tp a = num, b = den, c = o.num, d = o.den;
        // (a/b) / (c/d) = (a/b) * (d/c), cross-cancel first
        _Tp g1 = __gcd_abs<_Tp>(a, c);
        if (g1 != _Tp()) { a /= g1; c /= g1; }
        _Tp g2 = __gcd_abs<_Tp>(d, b);
        if (g2 != _Tp()) { d /= g2; b /= g2; }
        r.num = a * d;
        r.den = b * c;
        if (r.den == _Tp()) throw divided_by_zero();
        r.normalize();
        return r;
    }

    fraction operator ^ (long long p) const {
        if (p == 0) return fraction(_Tp(1));
        if (num == _Tp() && p < 0) throw divided_by_zero();
        if (p < 0) {
            fraction inv(den, num);
            return inv ^ (-p);
        }
        fraction base = *this;
        fraction res(_Tp(1));
        long long e = p;
        while (e > 0) {
            if (e & 1) res = res * base;
            e >>= 1;
            if (e) base = base * base;
        }
        return res;
    }

    fraction &operator += (const fraction &o) { return *this = *this + o; }
    fraction &operator -= (const fraction &o) { return *this = *this - o; }
    fraction &operator *= (const fraction &o) { return *this = *this * o; }
    fraction &operator /= (const fraction &o) { return *this = *this / o; }
    fraction &operator ^= (long long p) { return *this = *this ^ p; }

    explicit operator double() const {
        double a = static_cast<double>(num);
        double b = static_cast<double>(den);
        return a / b;
    }
    explicit operator bool() const { return num != _Tp(); }

    friend bool operator == (const fraction &a, const fraction &b) {
        return a.num == b.num && a.den == b.den;
    }
    friend bool operator < (const fraction &a, const fraction &b) {
        return a.num * b.den < b.num * a.den;
    }

    friend std::ostream & operator << (std::ostream &os, const fraction &f) {
        os << f.num << '/' << f.den;
        return os;
    }
};
