// ==================== 幾何 ====================

using real_t = double;
constexpr real_t EPS = 1e-9;

int sgn(real_t a) { return (a < -EPS) ? -1 : (a > EPS ? 1 : 0); }

struct point {
    real_t x, y;
    point(real_t x = 0, real_t y = 0) : x(x), y(y) {}

    point operator+(const point& p) const { return point(x + p.x, y + p.y); }
    point operator-(const point& p) const { return point(x - p.x, y - p.y); }
    point operator*(real_t k) const { return point(x * k, y * k); }
    point operator/(real_t k) const { return point(x / k, y / k); }

    bool operator<(const point& p) const {
        return sgn(x - p.x) != 0 ? x < p.x : sgn(y - p.y) < 0;
    }
    bool operator==(const point& p) const {
        return sgn(x - p.x) == 0 && sgn(y - p.y) == 0;
    }

    real_t norm() const { return x * x + y * y; }
    real_t abs() const { return hypot(x, y); }
};

real_t dot(const point& a, const point& b) { return a.x * b.x + a.y * b.y; }
real_t cross(const point& a, const point& b) { return a.x * b.y - a.y * b.x; }

// 反時計回りに theta [rad] 回転
point rotate(const point& p, real_t theta) {
    return point(p.x * cos(theta) - p.y * sin(theta), p.x * sin(theta) + p.y * cos(theta));
}

// 3点 a, b, c の位置関係 (a -> b -> c)
// +1: 反時計回り, -1: 時計回り, +2: c--a--b, -2: a--b--c, 0: a--c--b
int ccw(point a, point b, point c) {
    b = b - a;
    c = c - a;
    if (sgn(cross(b, c)) > 0) return +1;
    if (sgn(cross(b, c)) < 0) return -1;
    if (sgn(dot(b, c)) < 0) return +2;
    if (b.norm() < c.norm()) return -2;
    return 0;
}

// 線分 ab と線分 cd の交差判定（端点接触も含む）
bool intersect(const point& a, const point& b, const point& c, const point& d) {
    return ccw(a, b, c) * ccw(a, b, d) <= 0 && ccw(c, d, a) * ccw(c, d, b) <= 0;
}

// 偏角ソート用比較関数 (-pi <= atan2 < pi)
bool arg_cmp(const point& a, const point& b) {
    int ha = (a.y < 0 || (a.y == 0 && a.x < 0)) ? 0 : 1;
    int hb = (b.y < 0 || (b.y == 0 && b.x < 0)) ? 0 : 1;
    if (ha != hb) return ha < hb;
    return cross(a, b) > 0;
}

// 使用例:
// point a(0, 0), b(4, 0), c(2, 2), d(2, -2);
// real_t d_ab = (b - a).abs();            // 2点間の距離
// point rot = rotate(b, M_PI / 2);        // 反時計回りに90度回転
// bool cross_flag = intersect(a, b, c, d); // 線分 ab と線分 cd の交差判定
//
// vector<point> pts = {a, b, c, d};
// sort(all(pts), arg_cmp);                // 原点中心の偏角ソート

