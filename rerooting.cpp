// ==================== rerooting（全方位木DP） ====================

template <class DP, class Cost = int>
struct rerooting {
    struct edge {
        int to;
        Cost cost;
    };

    int n;
    vector<vector<edge>> g;
    vector<DP> sub, ans;

    rerooting(int n) : n(n), g(n) {}

    // 無向辺を追加（重みなしなら cost は省略可）
    void add_edge(int u, int v, Cost cost = 1) {
        g[u].push_back({v, cost});
        g[v].push_back({u, cost});
    }

    // e         : モノイドの単位元
    // merge     : (DP a, DP b) -> DP            部分木同士の結合
    // put_edge  : (DP d, int v, int to, Cost c) -> DP  子 to の結果に辺(v-to)を反映
    // put_vertex: (DP d, int v) -> DP           子を集約した値に頂点 v 自身の情報を反映
    template <class Merge, class PutEdge, class PutVertex>
    vector<DP> build(DP e, Merge merge, PutEdge put_edge, PutVertex put_vertex) {
        sub.assign(n, e);
        ans.assign(n, e);

        auto dfs1 = [&](auto& self, int v, int p) -> void {
            DP acc = e;
            for (const auto& ed : g[v]) {
                if (ed.to == p) continue;
                self(self, ed.to, v);
                acc = merge(acc, put_edge(sub[ed.to], v, ed.to, ed.cost));
            }
            sub[v] = put_vertex(acc, v);
        };

        auto dfs2 = [&](auto& self, int v, int p, DP from_parent) -> void {
            int deg = (int)g[v].size();
            vector<DP> vals(deg);
            for (int i = 0; i < deg; i++) {
                const auto& ed = g[v][i];
                if (ed.to == p) {
                    vals[i] = from_parent;
                } else {
                    vals[i] = put_edge(sub[ed.to], v, ed.to, ed.cost);
                }
            }

            vector<DP> pref(deg + 1, e), suff(deg + 1, e);
            for (int i = 0; i < deg; i++) pref[i + 1] = merge(pref[i], vals[i]);
            for (int i = deg - 1; i >= 0; i--) suff[i] = merge(vals[i], suff[i + 1]);

            ans[v] = put_vertex(pref[deg], v);

            for (int i = 0; i < deg; i++) {
                const auto& ed = g[v][i];
                if (ed.to == p) continue;
                DP without_child = put_vertex(merge(pref[i], suff[i + 1]), v);
                self(self, ed.to, v, put_edge(without_child, ed.to, v, ed.cost));
            }
        };

        if (n > 0) {
            dfs1(dfs1, 0, -1);
            dfs2(dfs2, 0, -1, e);
        }
        return ans;
    }
};

// 使用例（各頂点からの最遠距離を求める場合）:
// rerooting<ll, ll> rr(n);
// rr.add_edge(0, 1, 5);
// auto merge = [](ll a, ll b) { return max(a, b); };
// auto put_edge = [](ll d, int v, int to, ll c) { return d + c; };
// auto put_vertex = [](ll d, int v) { return d; };
// vector<ll> res = rr.build(0LL, merge, put_edge, put_vertex);
