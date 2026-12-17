template <class T = __int128>
struct Fraction {
    T n, d; // undefined == (1, 0)
    static T g(T a, T b) { return b ? g(b, a % b) : (a < 0 ? -a : a); }
    Fraction(T n = 0, T d = 1) : n(n), d(d) {
        if (!d) { this->n = 1; return; }
        T k = g(n, d);
        this->n = n / k; this->d = d / k;
        if (this->d < 0) this->n = -this->n, this->d = -this->d;
    }
    bool undef() const { return d == 0; }
    Fraction operator+(Fraction o) const { return {n * o.d + o.n * d, d * o.d}; }
    Fraction operator-(Fraction o) const { return {n * o.d - o.n * d, d * o.d}; }
    Fraction operator*(Fraction o) const { return {n * o.n, d * o.d}; }
    Fraction operator/(Fraction o) const { return {n * o.d, d * o.n}; }
    bool operator==(Fraction o) const { return n == o.n && d == o.d; }
    bool operator<(Fraction o) const { return n * o.d < o.n * d; }
};