// ==================== pbds ====================
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
#include <ext/pb_ds/tree_policy.hpp>

// 1. 重複なし順序付き集合 (std::set + k番目取得・順位検索)
template <class T, class Compare = less<T>>
using ordered_set = __gnu_pbds::tree<
    T,
    __gnu_pbds::null_type,
    Compare,
    __gnu_pbds::rb_tree_tag,
    __gnu_pbds::tree_order_statistics_node_update
>;

// 2. 重複あり順序付き集合 (std::multiset相当)
template <class T>
struct ordered_multiset {
    int id = 0;
    ordered_set<pair<T, int>> st;

    // 要素を追加
    void insert(const T& x) {
        st.insert({x, id++});
    }

    // 要素を1個削除（存在しない場合は何もしない）
    void erase_one(const T& x) {
        auto it = st.lower_bound({x, 0});
        if (it != st.end() && it->first == x) {
            st.erase(it);
        }
    }

    // x 未満の要素数を返す
    int order_of_key(const T& x) const {
        return st.order_of_key({x, 0});
    }

    // 0-indexed で k 番目に小さい値を返す
    T find_by_order(int k) const {
        assert(0 <= k && k < size());
        return st.find_by_order(k)->first;
    }

    // x の個数を返す
    int count(const T& x) const {
        return order_of_key(x + 1) - order_of_key(x);
    }

    int size() const {
        return (int)st.size();
    }

    bool empty() const {
        return st.empty();
    }
};

// 3. 高機能優先度付きキュー (マージ・イテレータ削除・値更新が可能)
// デフォルトは最大値取り出し（降順）。最小値取り出しにしたい場合は pbds_pq<ll, greater<ll>> とする
template <class T, class Compare = less<T>>
using pbds_pq = __gnu_pbds::priority_queue<
    T,
    Compare,
    __gnu_pbds::pairing_heap_tag
>;

// 使用例:
// ordered_set<ll> st;
// st.insert(10); st.insert(20);
// ll val = *st.find_by_order(1);            // 0-indexedで1番目に小さい値 (20) ※イテレータが返る
// int cnt = st.order_of_key(15);            // 15未満の要素数 (1)
//
// ordered_multiset<ll> mst;
// mst.insert(10); mst.insert(10); mst.insert(20);
// ll mval = mst.find_by_order(1);           // 0-indexedで1番目に小さい値 (10) ※値が直接返る
// int mcnt = mst.order_of_key(20);          // 20未満の要素数 (2)
// mst.erase_one(10);                        // 10を1個だけ削除
//
// pbds_pq<ll> pq1, pq2;
// auto it = pq1.push(10);                   // 追加と同時にイテレータを取得
// pq1.modify(it, 30);                       // イテレータ指定で値を更新
// pq1.erase(it);                            // イテレータ指定で要素を削除
// pq2.push(50);
// pq1.join(pq2);                            // pq2の全要素をpq1にO(1)でマージ (pq2は空になる)
