# atcoder-libraries

AtCoder 用の C++ ライブラリ・スニペット集です。

## テンプレート・ユーティリティ

| ファイル名 | 概要 |
| :--- | :--- |
| [template.cpp](./template.cpp) | 基本テンプレート・マクロ・型定義 |
| [vector_extension.cpp](./vector_extension.cpp) | `std::vector` 向けの拡張関数・便利操作 |
| [compressor.cpp](./compressor.cpp) | 座標圧縮（1D / 2D / 隣接座標追加対応） |

## データ構造

| ファイル名 | 概要 |
| :--- | :--- |
| [erasable_pq.cpp](./erasable_pq.cpp) | 遅延削除による任意の要素を削除可能な優先度付きキュー |
| [pbds.cpp](./pbds.cpp) | GCC 拡張データ構造（`ordered_set` / `ordered_multiset` / `pbds_pq`） |
| [potential_dsu.cpp](./potential_dsu.cpp) | 重み付き（ポテンシャル付き）Union-Find |

## グラフ・木

| ファイル名 | 概要 |
| :--- | :--- |
| [shortest_path.cpp](./shortest_path.cpp) | 最短経路アルゴリズム（ダイクストラ法 / ワーシャルフロイド法など） |
| [lca.cpp](./lca.cpp) | 最近共通祖先（Lowest Common Ancestor） |
| [lowlink.cpp](./lowlink.cpp) | 無向グラフの橋・関節点検出（Lowlink） |
| [rerooting.cpp](./rerooting.cpp) | 抽象化全方位木 DP |

## 数学・整数論

| ファイル名 | 概要 |
| :--- | :--- |
| [comb.cpp](./comb.cpp) | 二項係数（nCr / 階乗・逆元前計算） |
| [sieve.cpp](./sieve.cpp) | エラトステネスの篩・素因数分解・約数列挙 |
| [extgcd.cpp](./extgcd.cpp) | 拡張ユークリッドの互除法・逆元計算 |
| [fraction.cpp](./fraction.cpp) | 有理数（分数）演算ライブラリ |
| [matrixpow.cpp](./matrixpow.cpp) | 行列累乗 |

## 文字列・配列アルゴリズム

| ファイル名 | 概要 |
| :--- | :--- |
| [RLE.cpp](./RLE.cpp) | ランレングス圧縮（Run-Length Encoding） |
| [rolling_hash.cpp](./rolling_hash.cpp) | ローリングハッシュ（部分文字列一致判定・LCP） |
| [trie.cpp](./trie.cpp) | トライ木（Trie / Binary Trie） |
| [editdistance.cpp](./editdistance.cpp) | 編集距離（レーベンシュタイン距離） |

## 幾何

| ファイル名 | 概要 |
| :--- | :--- |
| [geometry.cpp](./geometry.cpp) | 2次元幾何ライブラリ（点・直線・多角形・交差判定など） |
