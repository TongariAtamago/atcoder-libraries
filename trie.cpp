// ==================== trie & binary_trie ====================

// 文字列用 Trie木
template <int char_size = 26, int base = 'a'>
struct trie {
    struct node {
        array<int, char_size> next;
        int accept = 0; // そのノードで終わる文字列の数
        int common = 0; // そのノードを通過した文字列の数（接頭辞の数）
        node() { next.fill(-1); }
    };

    vector<node> nodes;
    trie() { nodes.emplace_back(); }

    void insert(const string& s) {
        int cur = 0;
        nodes[cur].common++;
        for (char c : s) {
            int idx = c - base;
            if (nodes[cur].next[idx] == -1) {
                nodes[cur].next[idx] = nodes.size();
                nodes.emplace_back();
            }
            cur = nodes[cur].next[idx];
            nodes[cur].common++;
        }
        nodes[cur].accept++;
    }

    int count_exact(const string& s) const {
        int cur = 0;
        for (char c : s) {
            int idx = c - base;
            if (nodes[cur].next[idx] == -1) return 0;
            cur = nodes[cur].next[idx];
        }
        return nodes[cur].accept;
    }

    int count_prefix(const string& s) const {
        int cur = 0;
        for (char c : s) {
            int idx = c - base;
            if (nodes[cur].next[idx] == -1) return 0;
            cur = nodes[cur].next[idx];
        }
        return nodes[cur].common;
    }
};

// 整数用 01-Trie (B はビット幅: int なら 30, ll なら 60)
template <class T = ll, int B = 60>
struct binary_trie {
    struct node {
        int next[2] = {-1, -1};
        int count = 0;
    };

    vector<node> nodes;
    T lazy_xor = 0; // 集合全体にかかっている XOR 値

    binary_trie() { nodes.emplace_back(); }

    int size() const { return nodes[0].count; }
    bool empty() const { return size() == 0; }

    // 集合の全要素に x を XOR する O(1)
    void xor_all(T x) { lazy_xor ^= x; }

    // 値 x を 1個追加
    void insert(T x) {
        x ^= lazy_xor;
        int cur = 0;
        nodes[cur].count++;
        for (int b = B - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            if (nodes[cur].next[bit] == -1) {
                nodes[cur].next[bit] = nodes.size();
                nodes.emplace_back();
            }
            cur = nodes[cur].next[bit];
            nodes[cur].count++;
        }
    }

    // 値 x を 1個削除（x が含まれていることが前提）
    void erase(T x) {
        assert(count(x) > 0);
        x ^= lazy_xor;
        int cur = 0;
        nodes[cur].count--;
        for (int b = B - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            cur = nodes[cur].next[bit];
            nodes[cur].count--;
        }
    }

    // 値 x の個数を返す
    int count(T x) const {
        x ^= lazy_xor;
        int cur = 0;
        for (int b = B - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            cur = nodes[cur].next[bit];
            if (cur == -1 || nodes[cur].count == 0) return 0;
        }
        return nodes[cur].count;
    }

    // 集合内の要素 y に対する min(y ^ x) を返す
    T min_xor(T x = 0) const {
        assert(!empty());
        x ^= lazy_xor;
        int cur = 0;
        T res = 0;
        for (int b = B - 1; b >= 0; b--) {
            int bit = (x >> b) & 1;
            int nxt = nodes[cur].next[bit];
            if (nxt != -1 && nodes[nxt].count > 0) {
                cur = nxt;
            } else {
                res |= (T(1) << b);
                cur = nodes[cur].next[bit ^ 1];
            }
        }
        return res;
    }

    // 集合内の要素 y に対する max(y ^ x) を返す
    T max_xor(T x = 0) const {
        assert(!empty());
        T mask = (B == 64) ? ~T(0) : ((T(1) << B) - 1);
        return min_xor(x ^ mask) ^ mask;
    }

    // 0-indexed で k 番目に小さい要素を返す
    T kth_element(int k) const {
        assert(0 <= k && k < size());
        int cur = 0;
        T res = 0;
        for (int b = B - 1; b >= 0; b--) {
            int l_bit = (lazy_xor >> b) & 1;
            int l_nxt = nodes[cur].next[l_bit];
            int l_cnt = (l_nxt != -1) ? nodes[l_nxt].count : 0;
            if (k < l_cnt) {
                cur = l_nxt;
            } else {
                k -= l_cnt;
                res |= (T(1) << b);
                cur = nodes[cur].next[l_bit ^ 1];
            }
        }
        return res;
    }
};

// 使用例:
// // 1. 文字列 Trie
// trie<> tr;
// tr.insert("atcoder");
// int c = tr.count_prefix("atc");       // "atc" から始まる文字列の個数
//
// // 2. 01-Trie (XOR最小・最大・k番目)
// binary_trie<ll, 60> bt;
// bt.insert(5);
// bt.insert(10);
// bt.xor_all(3);                        // 全要素を ^3 する（集合は {6, 9} になる）
// ll mn = bt.min_xor(4);                // min(6^4, 9^4) = 2
// ll mx = bt.max_xor(4);                // max(6^4, 9^4) = 13
// ll k0 = bt.kth_element(0);            // 0番目に小さい要素 (= 6)
