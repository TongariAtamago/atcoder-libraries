// ==================== lowlink ====================

struct lowlink {
    int n;
    vector<vector<pair<int, int>>> g; // {隣接頂点, 辺ID}
    vector<int> ord, low;
    vector<int> articulation_points;  // 関節点のリスト
    vector<pair<int, int>> bridges;   // 橋のリスト {u, v} (u < v)
    vector<int> bridge_ids;           // 橋となる辺のIDリスト
    int edge_cnt = 0;

    lowlink(int n) : n(n), g(n) {}

    // 無向辺を追加
    void add_edge(int u, int v) {
        g[u].push_back({v, edge_cnt});
        g[v].push_back({u, edge_cnt});
        edge_cnt++;
    }

    // 橋と関節点を検出
    void build() {
        ord.assign(n, -1);
        low.assign(n, -1);
        articulation_points.clear();
        bridges.clear();
        bridge_ids.clear();

        int timer = 0;
        auto dfs = [&](auto& self, int v, int pe) -> void {
            ord[v] = low[v] = timer++;
            bool is_ap = false;
            int child_cnt = 0;

            for (auto [to, id] : g[v]) {
                if (id == pe) continue; // 親へ戻る同じ辺は無視（多重辺は通る）
                if (ord[to] != -1) {
                    low[v] = min(low[v], ord[to]);
                } else {
                    child_cnt++;
                    self(self, to, id);
                    low[v] = min(low[v], low[to]);
                    if (pe != -1 && ord[v] <= low[to]) is_ap = true;
                    if (ord[v] < low[to]) {
                        bridges.push_back({min(v, to), max(v, to)});
                        bridge_ids.push_back(id);
                    }
                }
            }
            if (pe == -1 && child_cnt >= 2) is_ap = true;
            if (is_ap) articulation_points.push_back(v);
        };

        for (int i = 0; i < n; i++) {
            if (ord[i] == -1) dfs(dfs, i, -1);
        }
        sort(articulation_points.begin(), articulation_points.end());
        sort(bridges.begin(), bridges.end());
        sort(bridge_ids.begin(), bridge_ids.end());
    }
};

// 使用例:
// lowlink llk(n);
// llk.add_edge(0, 1);
// llk.add_edge(1, 2);
// llk.build();
// auto br = llk.bridges;                    // {{0, 1}, {1, 2}}
// auto ap = llk.articulation_points;        // {1}
