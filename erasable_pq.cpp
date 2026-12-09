// ==================== erasable_pq ====================

// デフォルトは最大値取り出し（降順）。最小値取り出しにしたい場合は erasable_pq<ll, greater<ll>> とする
template <class T, class Compare = less<T>>
struct erasable_pq {
    priority_queue<T, vector<T>, Compare> pq, del_pq;

    void clean() {
        while (!pq.empty() && !del_pq.empty() && pq.top() == del_pq.top()) {
            pq.pop();
            del_pq.pop();
        }
    }

    // 要素を追加
    void push(const T& x) {
        pq.push(x);
    }

    // 要素を1個削除（集合内に x が存在することが前提）
    void erase(const T& x) {
        del_pq.push(x);
    }

    // 先頭要素（最大値 or 最小値）を削除
    void pop() {
        clean();
        assert(!pq.empty());
        pq.pop();
    }

    // 先頭要素（最大値 or 最小値）を取得
    T top() {
        clean();
        assert(!pq.empty());
        return pq.top();
    }

    int size() const {
        return (int)pq.size() - (int)del_pq.size();
    }

    bool empty() const {
        return size() == 0;
    }
};

// 使用例:
// erasable_pq<ll> max_pq;                   // 最大値を取り出すPQ
// max_pq.push(10); max_pq.push(20);
// max_pq.erase(20);                         // 任意の要素を1個削除
// ll mx = max_pq.top();                     // 10
//
// erasable_pq<ll, greater<ll>> min_pq;      // 最小値を取り出すPQ
// min_pq.push(10); min_pq.push(5);
// ll mn = min_pq.top();                     // 5

