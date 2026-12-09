// ==================== lca ====================

struct lca {
    int n, log;
    vector<vector<int>> up;
    vector<int> depth;

    lca(int n, const vector<vector<int>>& g, int root = 0) : n(n), depth(n, 0) {
        log = 1;
        while ((1 << log) <= n) log++;
        up.assign(log, vector<int>(n, -1));

        auto dfs = [&](auto& self, int v, int p) -> void {
            up[0][v] = p;
            for (int to : g[v]) {
                if (to == p) continue;
                depth[to] = depth[v] + 1;
                self(self, to, v);
            }
        };
        dfs(dfs, root, -1);

        for (int k = 0; k + 1 < log; k++) {
            for (int v = 0; v < n; v++) {
                if (up[k][v] != -1) up[k + 1][v] = up[k][up[k][v]];
            }
        }
    }

    // u と v の最小共通祖先
    int query(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int k = 0; k < log; k++) {
            if ((diff >> k) & 1) u = up[k][u];
        }
        if (u == v) return u;
        for (int k = log - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    }

    // 2点間の距離（重み1）
    int dist(int u, int v) const {
        return depth[u] + depth[v] - 2 * depth[query(u, v)];
    }

    // u から k 個親をたどった頂点（存在しなければ -1）
    int kth_ancestor(int u, int k) const {
        for (int i = 0; i < log; i++) {
            if ((k >> i) & 1) {
                u = up[i][u];
                if (u == -1) return -1;
            }
        }
        return u;
    }
};

// 使用例:
// vector<vector<int>> g(n);
// g[u].push_back(v); g[v].push_back(u);
// lca tree(n, g, 0);               // 頂点数 n, 隣接リスト g, 根 0 で構築
// int p = tree.query(u, v);        // u と v の最小共通祖先
// int d = tree.dist(u, v);         // u と v の距離（辺の重み1）
// int anc = tree.kth_ancestor(u, k); // u から k 個親をたどった頂点（なければ -1）
