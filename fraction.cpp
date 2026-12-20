// ==================== fraction ====================
#include <iostream>
#include <numeric>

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

// 使用例:
// Fraction<> a(2, 4), b(1, 3);              // a は自動的に約分され 1/2 になる
// auto c = a + b;                           // 5/6
// bool ok = (a > b);                        // true (__int128 により大きな値でも誤差なく比較)
// double val = static_cast<double>(a);      // 0.5 (明示的な小数変換)
//
// // 直線の傾きなどを誤差なしで map / set のキーにする例:
// map<Fraction<>, int> slope_cnt;
// slope_cnt[Fraction<>(dy, dx)]++;          // 負の分母 (-3/-6 -> 1/2) も自動正規化される
