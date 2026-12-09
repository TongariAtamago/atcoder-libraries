// ==================== extgcd ====================

// ax + by = gcd(a, b) を満たす (x, y) を求め、gcd(a, b) を返す
ll extgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll d = extgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}

// mod m における a の逆元を返す（gcd(a, m) != 1 のときは -1）
ll mod_inv(ll a, ll m) {
    ll x, y;
    ll g = extgcd(a, m, x, y);
    if (g != 1) return -1;
    x %= m;
    if (x < 0) x += m;
    return x;
}

// 使用例:
// ll x, y;
// ll g = extgcd(a, b, x, y); // a*x + b*y = g
