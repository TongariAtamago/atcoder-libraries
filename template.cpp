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

// ==================== グリッド・定数 ====================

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

// constexpr int INF = 1e9;
constexpr ll INF = 4e18;

static const long long int MOD = 998244353;
// static const long long int MOD = 1000000007;

// ==================== vectorの拡張 ====================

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

// vectorのスカラー四則演算

// +=, -=, *=, /=, %= の定義（多次元vectorにも自動で再帰適用される）
template<class T, class U>
std::vector<T>& operator+=(std::vector<T>& vec, const U& val) {
    for (auto& item : vec) item += val;
    return vec;
}

template<class T, class U>
std::vector<T>& operator-=(std::vector<T>& vec, const U& val) {
    for (auto& item : vec) item -= val;
    return vec;
}

template<class T, class U>
std::vector<T>& operator*=(std::vector<T>& vec, const U& val) {
    for (auto& item : vec) item *= val;
    return vec;
}

template<class T, class U>
std::vector<T>& operator/=(std::vector<T>& vec, const U& val) {
    for (auto& item : vec) item /= val;
    return vec;
}

template<class T, class U>
std::vector<T>& operator%=(std::vector<T>& vec, const U& val) {
    for (auto& item : vec) item %= val;
    return vec;
}

// +, -, *, /, % の定義（コピーを作って複合代入演算子を呼ぶ）
template<class T, class U>
std::vector<T> operator+(std::vector<T> vec, const U& val) { return vec += val; }

template<class T, class U>
std::vector<T> operator-(std::vector<T> vec, const U& val) { return vec -= val; }

template<class T, class U>
std::vector<T> operator*(std::vector<T> vec, const U& val) { return vec *= val; }

template<class T, class U>
std::vector<T> operator/(std::vector<T> vec, const U& val) { return vec /= val; }

template<class T, class U>
std::vector<T> operator%(std::vector<T> vec, const U& val) { return vec %= val; }


// ==================== 繰り返し2乗法 ====================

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

long long int mod_pow(long long int a, long long int n) {
    long long int r = 1;
    while (n > 0) {
        if (n & 1) r = r * a % MOD;
        a = a * a % MOD;
        n >>= 1;
    }
    return r;
}

// その他、必要なライブラリは参照を忘れないこと

// ==================== メイン実装 ====================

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
