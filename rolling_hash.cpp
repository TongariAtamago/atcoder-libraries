// ==================== rolling_hash ====================

struct rolling_hash {
    static constexpr uint64_t mod = (1ULL << 61) - 1;
    uint64_t base;
    vector<uint64_t> hashed, power;

    static inline uint64_t add(uint64_t a, uint64_t b) {
        a += b;
        if (a >= mod) a -= mod;
        return a;
    }

    static inline uint64_t mul(uint64_t a, uint64_t b) {
        __uint128_t t = (__uint128_t)a * b;
        uint64_t res = (uint64_t)(t >> 61) + (uint64_t)(t & mod);
        if (res >= mod) res -= mod;
        return res;
    }

    static uint64_t generate_base() {
        mt19937_64 mt(chrono::steady_clock::now().time_since_epoch().count());
        uniform_int_distribution<uint64_t> dist(1000, mod - 2);
        return dist(mt);
    }

    rolling_hash() {}
    rolling_hash(const string& s, uint64_t b = 0) {
        base = (b == 0 ? generate_base() : b);
        int n = s.size();
        hashed.assign(n + 1, 0);
        power.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            power[i + 1] = mul(power[i], base);
            hashed[i + 1] = add(mul(hashed[i], base), (uint64_t)s[i]);
        }
    }

    // 半開区間 [l, r) のハッシュ値を取得 O(1)
    uint64_t get(int l, int r) const {
        uint64_t ret = hashed[r] + mod - mul(hashed[l], power[r - l]);
        if (ret >= mod) ret -= mod;
        return ret;
    }

    // 2つのハッシュ値 h1 (長さ len1) と h2 を連結したハッシュ値
    uint64_t connect(uint64_t h1, uint64_t h2, int len2) const {
        return add(mul(h1, power[len2]), h2);
    }
};
