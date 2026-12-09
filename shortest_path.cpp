// ==================== 最短経路 ====================

struct edge {
    int to;
    ll cost;
};

// ダイクストラ法: 始点 s からの最短距離（到達不可は INF）
vector<ll> dijkstra(int n, const vector<vector<edge>>& g, int s) {
    vector<ll> dist(n, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[s] = 0;
    pq.emplace(0, s);

    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (dist[v] < d) continue;
        for (const auto& e : g[v]) {
            if (dist[e.to] > dist[v] + e.cost) {
                dist[e.to] = dist[v] + e.cost;
                pq.emplace(dist[e.to], e.to);
            }
        }
    }
    return dist;
}

// ダイクストラ法（経路復元つき）: s から t への頂点リスト（到達不可なら空）
vector<int> dijkstra_path(int n, const vector<vector<edge>>& g, int s, int t) {
    vector<ll> dist(n, INF);
    vector<int> prev(n, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[s] = 0;
    pq.emplace(0, s);

    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (dist[v] < d) continue;
        for (const auto& e : g[v]) {
            if (dist[e.to] > dist[v] + e.cost) {
                dist[e.to] = dist[v] + e.cost;
                prev[e.to] = v;
                pq.emplace(dist[e.to], e.to);
            }
        }
    }
    if (dist[t] == INF) return {};
    vector<int> path;
    for (int cur = t; cur != -1; cur = prev[cur]) path.push_back(cur);
    reverse(all(path));
    return path;
}

// ワーシャルフロイド法: dist[i][i] = 0, 辺なしは INF で初期化した配列を渡す
void warshall_floyd(vector<vector<ll>>& dist) {
    int n = dist.size();
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (dist[i][k] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (dist[k][j] == INF) continue;
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}

// 使用例:
// vector<vector<edge>> g(n);
// g[u].push_back({v, cost});
// vector<ll> dist = dijkstra(n, g, 0);          // 始点 0 からの最短距離
// vector<int> path = dijkstra_path(n, g, 0, t); // 0 -> t の最短経路（頂点列）
//
// vector<vector<ll>> mat(n, vector<ll>(n, INF));
// rep(i, n) mat[i][i] = 0;
// mat[u][v] = min(mat[u][v], cost);
// warshall_floyd(mat);                          // 全点対最短距離に更新
