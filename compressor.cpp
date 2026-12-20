// ==================== 座標圧縮 ====================

template <class T>
struct compressor {
    vector<T> xs;
    bool built = false;

    // 座標を追加
    void add(const T& x) {
        xs.push_back(x);
        built = false;
    }

    // 配列をまとめて追加
    void add(const vector<T>& v) {
        for (const auto& x : v) xs.push_back(x);
        built = false;
    }

    // 区間 [l, r) やマス目の圧縮用（x と x + d を両方追加）
    void add_with_neighbor(const T& x, T d = 1) {
        xs.push_back(x);
        xs.push_back(x + d);
        built = false;
    }

    // ソートと重複削除を実行
    void build() {
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        built = true;
    }

    // 元の値 x に対応する圧縮後のインデックス (0-indexed) を取得
    int get(const T& x) const {
        assert(built);
        return (int)(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
    }

    // 圧縮後のインデックス i から元の値を復元
    const T& operator[](int i) const {
        assert(built);
        return xs[i];
    }

    int size() const {
        assert(built);
        return (int)xs.size();
    }
};

// 2次元座標圧縮
template <class T>
struct compressor_2d {
    compressor<T> cx, cy;

    void add(const T& x, const T& y) {
        cx.add(x);
        cy.add(y);
    }

    // マス目・矩形領域の圧縮用（x, x+1 と y, y+1 を追加）
    void add_rect(const T& x1, const T& y1, const T& x2, const T& y2) {
        cx.add(x1); cx.add(x2);
        cy.add(y1); cy.add(y2);
    }

    void build() {
        cx.build();
        cy.build();
    }

    pair<int, int> get(const T& x, const T& y) const {
        return {cx.get(x), cy.get(y)};
    }

    pair<int, int> size() const {
        return {cx.size(), cy.size()};
    }
};

// 使用例:
// compressor<ll> comp;
// comp.add(100); comp.add(10); comp.add(100);
// comp.build();
// int idx = comp.get(100);                  // 1
// ll orig = comp[0];                        // 10
// int sz = comp.size();                     // 2
//
// compressor_2d<ll> comp2;
// comp2.add(100, 500); comp2.add(10, 200);
// comp2.build();
// auto [ix, iy] = comp2.get(100, 500);      // {1, 1}
