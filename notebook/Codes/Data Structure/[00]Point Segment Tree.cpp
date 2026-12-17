template<class T> struct ST {
  int n; vector<T> t;
  const T neg = numeric_limits<T>::lowest(); // neg is the initializer, -inf for max st
  ST(vector<T>& a) : n(a.size() - 1), t(4 * n + 4) { if (n > 0) build(1, 1, n, a); }
  void build(int u, int b, int e, vector<T>& a) {
    if (b == e) { t[u] = a[b]; return; }
    int m = (b + e) >> 1, l = u << 1, r = l | 1;
    build(l, b, m, a); build(r, m + 1, e, a);
    t[u] = max(t[l], t[r]);
  }
  void upd(int u, int b, int e, int i, T x) {
    if (b > i || e < i) return;
    if (b == e && i == b) { t[u] = x; return; }
    int m = (b + e) >> 1, l = u << 1, r = l | 1;
    upd(l, b, m, i, x); upd(r, m + 1, e, i, x);
    t[u] = max(t[l], t[r]);
  }
  T query(int u, int b, int e, int i, int j) {
    if (b > j || e < i) return neg;
    if (b >= i && e <= j) return t[u];
    int m = (b + e) >> 1, l = u << 1, r = l | 1;
    T L = query(l, b, m, i, j), R = query(r, m + 1, e, i, j);
    return max(L, R);
  }
  void upd(int i, T x) { upd(1, 1, n, i, x); }
  T query(int i, int j) { return query(1, 1, n, i, j); }
};
// usage: vector<long long> a(n + 1); fill a[1..n]; ST<long long> seg(a);
// C++17 also allows: ST seg(a);
// usage: vector<int> a(n + 1); fill a[1..n]; ST seg(a); seg.upd(i, x); seg.query(l, r);
int32_t main() {
    vector<int> a = {1, 2, 3, 2 ,1};
    ST<int> seg(a);
    cout << seg.query(1, 4) << '\n';
    seg.upd(4, 10);
    cout << seg.query(1, 4) << '\n';
}