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
