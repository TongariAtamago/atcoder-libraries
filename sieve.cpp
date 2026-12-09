// ==================== sieve / 整数論 ====================

// 約数列挙 O(sqrt(N))
vector<ll> divisors(ll n) {
    vector<ll> res;
    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            res.push_back(i);
            if (i * i != n) res.push_back(n / i);
        }
    }
    sort(all(res));
    return res;
}

// 素因数分解 O(sqrt(N))
vector<pair<ll, int>> prime_factorize(ll n) {
    vector<pair<ll, int>> res;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i != 0) continue;
        int ex = 0;
        while (n % i == 0) { ex++; n /= i; }
        res.emplace_back(i, ex);
    }
    if (n != 1) res.emplace_back(n, 1);
    return res;
}

// エラトステネスの篩 + 高速素因数分解 (SPF)
struct sieve {
    int n;
    vector<int> f, primes;
    sieve(int n = 1) : n(n), f(n + 1) {
        f[0] = f[1] = -1;
        for (ll i = 2; i <= n; i++) {
            if (f[i]) continue;
            primes.push_back(i);
            f[i] = i;
            for (ll j = i * i; j <= n; j += i) {
                if (!f[j]) f[j] = i;
            }
        }
    }
    bool is_prime(int x) const { return f[x] == x; }
    vector<pair<int, int>> factorize(int x) const {
        vector<pair<int, int>> res;
        while (x != 1) {
            int p = f[x], c = 0;
            while (f[x] == p) { x /= p; c++; }
            res.emplace_back(p, c);
        }
        return res;
    }
};
