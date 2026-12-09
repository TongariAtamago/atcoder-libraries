#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;
using ll = long long;
#define rep1(a)          for(ll i = 0; i < a; i++)
#define rep2(i, a)       for(ll i = 0; i < a; i++)
#define rep3(i, a, b)    for(ll i = a; i < b; i++)
#define rep4(i, a, b, c) for(ll i = a; i < b; i += c)
#define overload4(a, b, c, d, e, ...) e
#define rep(...) overload4(__VA_ARGS__, rep4, rep3, rep2, rep1)(__VA_ARGS__)

#define all(v) v.begin(),v.end()

// using P = pair<int,int>;
// using LP = pair<ll, ll>;
// using VI = vector<int>;
// using VL = vector<ll>;
// using VP = vector<P>;
// using VLP = vector<LP>;
// using VVI = vector<vector<int>>;
// using VVL = vector<vector<ll>>;

//4方向
constexpr int dy4[]={0, 1, 0, -1};
constexpr int dx4[]={1, 0, -1, 0};
//8方向
constexpr int dy8[] = {-1, -1, -1, 0, 0, 1, 1, 1};
constexpr int dx8[] = {-1, 0, 1, -1, 1, -1, 0, 1}; 
// 範囲内か判定
bool in_grid(int x, int y, int H, int W) {
    return (0 <= x && x < H && 0 <= y && y < W);
}

// 1次元vectorの出力
template<class T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) {
    long long int n = vec.size();
    for (long long int i = 0; i < n; ++i) {
        os << vec[i] << (i == n - 1 ? "" : " ");
    }
    return os;
}
// 2次元vectorの出力
template<class T>
std::ostream& operator<<(std::ostream& os, const std::vector<std::vector<T>>& vec) {
    long long int n = vec.size();
    for (long long int i = 0; i < n; ++i) {
        os << vec[i] << (i == n - 1 ? "" : "\n");
    }
    return os;
}
// 1次元vectorの入力
template<class T>
std::istream& operator>>(std::istream& is, std::vector<T>& vec) {
    for (T& item : vec) {
        is >> item;
    }
    return is;
}
// 2次元vectorの入力
template<class T>
std::istream& operator>>(std::istream& is, std::vector<std::vector<T>>& vec) {
    for (auto& row : vec) {
        is >> row;
    }
    return is;
}

//繰り返し二乗法
template <class T>
T pow(T x, long long n) {
    T ret = 1;
    while (n > 0) {
        if (n & 1) ret *= x;
        x *= x;
        n >>= 1;
    }
    return ret;
}

// constexpr int INF = 1e9;
constexpr ll INF = 4e18;

static const long long int MOD = 998244353;
// static const long long int MOD = 1000000007;

long long int mod_pow(long long int a, long long int n) {
    long long int r = 1;
    while (n > 0) {
        if (n & 1) r = r * a % MOD;
        a = a * a % MOD;
        n >>= 1;
    }
    return r;
}

template <class T = long long>
struct Fraction {
    T num, den;

    constexpr Fraction(T num = 0, T den = 1) noexcept : num(num), den(den) {
        reduce();
    }

    constexpr void reduce() noexcept {
        if (den < 0) {
            den = -den;
            num = -num;
        }
        if (num == 0) {
            den = 1;
            return;
        }
        T g = std::gcd(num < 0 ? -num : num, den < 0 ? -den : den);
        num /= g;
        den /= g;
    }

    // 単項マイナス
    constexpr Fraction operator-() const noexcept { return Fraction(-num, den); }

    constexpr Fraction& operator++() noexcept {
        num += den;
        return *this;
    }
    constexpr Fraction& operator--() noexcept {
        num -= den;
        return *this;
    }

    constexpr Fraction& operator+=(const Fraction& rhs) noexcept {
        T g = std::gcd(den, rhs.den);
        num = num * (rhs.den / g) + rhs.num * (den / g);
        den = (den / g) * rhs.den;
        reduce();
        return *this;
    }
    constexpr Fraction& operator-=(const Fraction& rhs) noexcept {
        return *this += (-rhs);
    }
    constexpr Fraction& operator*=(const Fraction& rhs) noexcept {
        T g1 = std::gcd(num < 0 ? -num : num, rhs.den);
        T g2 = std::gcd(rhs.num < 0 ? -rhs.num : rhs.num, den);
        num = (num / g1) * (rhs.num / g2);
        den = (den / g2) * (rhs.den / g1);
        return *this;
    }
    constexpr Fraction& operator/=(const Fraction& rhs) noexcept {
        return *this *= Fraction(rhs.den, rhs.num);
    }

    friend constexpr Fraction operator+(Fraction lhs, const Fraction& rhs) noexcept { return lhs += rhs; }
    friend constexpr Fraction operator-(Fraction lhs, const Fraction& rhs) noexcept { return lhs -= rhs; }
    friend constexpr Fraction operator*(Fraction lhs, const Fraction& rhs) noexcept { return lhs *= rhs; }
    friend constexpr Fraction operator/(Fraction lhs, const Fraction& rhs) noexcept { return lhs /= rhs; }

    // C++20以前でも動作する比較演算子（__int128でオーバーフロー防止）
    constexpr bool operator<(const Fraction& rhs) const noexcept {
        return (__int128)num * rhs.den < (__int128)den * rhs.num;
    }
    constexpr bool operator<=(const Fraction& rhs) const noexcept {
        return (__int128)num * rhs.den <= (__int128)den * rhs.num;
    }
    constexpr bool operator>(const Fraction& rhs) const noexcept {
        return (__int128)num * rhs.den > (__int128)den * rhs.num;
    }
    constexpr bool operator>=(const Fraction& rhs) const noexcept {
        return (__int128)num * rhs.den >= (__int128)den * rhs.num;
    }
    constexpr bool operator==(const Fraction& rhs) const noexcept {
        return num == rhs.num && den == rhs.den;
    }
    constexpr bool operator!=(const Fraction& rhs) const noexcept {
        return !(*this == rhs);
    }

    // 小数への変換
    template <class Float = double>
    constexpr explicit operator Float() const noexcept {
        return static_cast<Float>(num) / static_cast<Float>(den);
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        return os << f.num << "/" << f.den;
    }
};

// ==================== potential_dsu ====================

template <class T = ll>
struct potential_dsu {
    int _n;
    vector<int> parent_or_size;
    vector<T> diff_weight;

    potential_dsu() : _n(0) {}
    explicit potential_dsu(int n) : _n(n), parent_or_size(n, -1), diff_weight(n, T(0)) {}

    // weight(b) - weight(a) = w となるように併合する
    // すでに同じ連結成分で矛盾がある場合は {-1, false} を返す
    // 正常に併合できた（または矛盾がない）場合は {新しいリーダー, true} を返す
    pair<int, bool> merge(int a, int b, T w) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        w += weight(a);
        w -= weight(b);
        int x = leader(a), y = leader(b);
        if (x == y) {
            if (w != T(0)) return {-1, false};
            return {x, true};
        }
        if (-parent_or_size[x] < -parent_or_size[y]) {
            swap(x, y);
            w = -w;
        }
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        diff_weight[y] = w;
        return {x, true};
    }

    bool same(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        return leader(a) == leader(b);
    }

    int leader(int a) {
        assert(0 <= a && a < _n);
        if (parent_or_size[a] < 0) return a;
        int r = leader(parent_or_size[a]);
        diff_weight[a] += diff_weight[parent_or_size[a]];
        return parent_or_size[a] = r;
    }

    // 根（leader）を基準とした a のポテンシャルを取得
    T weight(int a) {
        assert(0 <= a && a < _n);
        leader(a);
        return diff_weight[a];
    }

    // weight(b) - weight(a) を取得（同じ連結成分であることが前提）
    T diff(int a, int b) {
        assert(0 <= a && a < _n);
        assert(0 <= b && b < _n);
        assert(same(a, b));
        return weight(b) - weight(a);
    }

    int size(int a) {
        assert(0 <= a && a < _n);
        return -parent_or_size[leader(a)];
    }

    vector<vector<int>> groups() {
        vector<int> leader_buf(_n), group_size(_n);
        for (int i = 0; i < _n; i++) {
            leader_buf[i] = leader(i);
            group_size[leader_buf[i]]++;
        }
        vector<vector<int>> result(_n);
        for (int i = 0; i < _n; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < _n; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(
            remove_if(result.begin(), result.end(),
                      [&](const vector<int>& v) { return v.empty(); }),
            result.end());
        return result;
    }
};

    // potential_dsu<> uf(n); // デフォルトは ll (mint や Fraction も指定可能)
    // auto [root, ok] = uf.merge(a, b, w); // weight(b) - weight(a) = w
    // if (!ok) { /* 矛盾あり */ }
    // if (uf.same(a, b)) cout << uf.diff(a, b) << "\n";


// ==================== 型ごとの演算 ====================

template <class T>
struct ModOp;

// long long int 用
template <>
struct ModOp<long long int> {
    static long long int one() { return 1; }

    static long long int zero() { return 0; }

    static long long int from_int(long long int x) {
        x %= MOD;
        if (x < 0) x += MOD;
        return x;
    }

    static long long int inv(long long int x) {
        return mod_pow(x, MOD - 2);
    }
};

// mint 用
template <int m>
struct ModOp<static_modint<m>> {
    using mint = static_modint<m>;

    static mint one() { return 1; }

    static mint zero() { return 0; }

    static mint from_int(long long int x) {
        return mint(x);
    }

    static mint inv(mint x) {
        return x.inv();
    }
};

// ==================== comb ====================

template <class T>
struct comb {
    vector<T> fact, inv_fact;

    comb() {}

    comb(int n) {
        init(n);
    }

    void init(int n) {
        fact.assign(n + 1, ModOp<T>::one());
        inv_fact.assign(n + 1, ModOp<T>::one());

        for (int i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * ModOp<T>::from_int(i);
        }

        inv_fact[n] = ModOp<T>::inv(fact[n]);
        for (int i = n; i >= 1; i--) {
            inv_fact[i - 1] = inv_fact[i] * ModOp<T>::from_int(i);
        }
    }

    // n!
    T fact_val(int n) const {
        return fact[n];
    }

    // nPr
    T P(int n, int r) const {
        if (r < 0 || r > n) return ModOp<T>::zero();
        return fact[n] * inv_fact[n - r];
    }

    // nCr
    T C(int n, int r) const {
        if (r < 0 || r > n) return ModOp<T>::zero();
        return fact[n] * inv_fact[r] * inv_fact[n - r];
    }

    // nHr
    T H(int n, int r) const {
        if (n == 0) {
            if (r == 0) return ModOp<T>::one();
            else return ModOp<T>::zero();
        }
        return C(n + r - 1, r);
    }

    // comb(n,k) と書けるように
    T operator()(int n, int k) const {
        return C(n, k);
    }
};

    // comb<long long int> C(2000000);

    // cout << C(5, 2) << "\n";
    // cout << C.C(5, 2) << "\n";
    // cout << C.P(5, 2) << "\n";

    // using mint = modint998244353;

    // comb<mint> C(2000000);

    // cout << C(5, 2).val() << "\n";
    // cout << C.P(5, 2).val() << "\n";


void solve(){
    
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int kkk = 1;
  while(kkk--){
    solve();
  }
  return 0;
}
