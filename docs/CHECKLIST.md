# 教材逐节对照表

全部算法已实现并通过测试（57 个算法 / 177 组用例）。状态：全部 ✅。

## 第 1 章 图的基本概念

| 节 | 内容 | 文件 |
| :--- | :--- | :--- |
| 1.2 | 图的表示（邻接表 + 边表） | `include/graph/graph.hpp` |
| 1.3 | 子图、诱导子图 | `algo/ch01_basic/graph_ops.cpp`（op=5） |
| 1.3 | 同构判定（小图） | `algo/ch01_basic/graph_isomorphism.cpp` |
| 1.4 | 补图、并、交、差、笛卡尔积 | `algo/ch01_basic/graph_ops.cpp`（op=0..4） |

## 第 2 章 连通和遍历

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 2.1.2 | DFS、连通分量 | `algo/ch02_connectivity/dfs_components.cpp` |
| 2.2.2 | 割点、割边 | `algo/ch02_connectivity/cut_vertex_bridge.cpp` |
| 2.3.2 | BFS、最短路、最短路树、多源 BFS | `algo/ch02_connectivity/bfs_shortest.cpp` |
| 2.3.2 | 树的直径、重心 | `algo/ch02_connectivity/tree_diameter.cpp`、`tree_centroid.cpp` |

## 第 3 章 圈和遍历

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 3.1.2 | 生成森林（BFS 树） | `algo/ch03_cycles/spanning_forest.cpp` |
| 3.1.2 | 最小环 | `algo/ch03_cycles/girth.cpp` |
| 3.2.2 | 二分图判定 | `algo/ch03_cycles/bipartite_check.cpp` |
| 3.3.2 | 欧拉路 / 欧拉回路（有向 + 无向） | `algo/ch03_cycles/euler_trail.cpp` |
| 3.4.2 | 哈密尔顿回路（状压 DP / 回溯） | `algo/ch03_cycles/hamiltonian.cpp` |

## 第 4 章 连通度

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 4.1.2 | 点双连通分量（块） | `algo/ch04_connectivity/biconnected_components.cpp` |
| 4.1.2 | 块割点树 | `algo/ch04_connectivity/block_cut_tree.cpp` |
| 4.1.2 | 边双连通分量 | `algo/ch04_connectivity/bridge_connected_components.cpp` |
| 4.2.2 | 边连通度 λ、点连通度 κ | `algo/ch04_connectivity/connectivity.cpp` |
| 4.2.2 | 全局最小割（Stoer-Wagner） | `algo/ch04_connectivity/stoer_wagner.cpp` |

## 第 5 章 匹配

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 5.1.2.1 | 匈牙利算法 | `algo/ch05_matching/hungarian.cpp` |
| 5.1.2.2 | Hopcroft-Karp | `algo/ch05_matching/hopcroft_karp.cpp` |
| 5.1.2.3 | 花算法（一般图最大匹配） | `algo/ch05_matching/blossom.cpp` |
| 5.2 | 二分图完美匹配判定 | `algo/ch05_matching/bipartite_perfect_matching.cpp` |
| 5.2 | 带权完美匹配（KM） | `algo/ch05_matching/km.cpp` |
| 5.2 | König 最小点覆盖构造 | `algo/ch05_matching/konig_vertex_cover.cpp` |

## 第 6 章 赋权图

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 6.1.2 | Dijkstra | `algo/ch06_weighted/dijkstra.cpp` |
| 6.1.2 | Bellman-Ford | `algo/ch06_weighted/bellman_ford.cpp` |
| 6.1.2 | Floyd-Warshall | `algo/ch06_weighted/floyd.cpp` |
| 6.1.2 | Johnson | `algo/ch06_weighted/johnson.cpp` |
| 6.2.2.1 | Prim | `algo/ch06_weighted/prim.cpp` |
| 6.2.2.2 | Kruskal | `algo/ch06_weighted/kruskal.cpp` |
| 6.2.2 | 最小生成森林 | `algo/ch06_weighted/mst_forest.cpp` |
| 6.2.2 | 次小生成树 | `algo/ch06_weighted/second_mst.cpp` |
| 6.3.2 | 中国邮递员（无向） | `algo/ch06_weighted/chinese_postman.cpp` |
| 6.3.2 | 中国邮递员（有向） | `algo/ch06_weighted/chinese_postman_directed.cpp` |
| 6.4.2 | TSP（作业排除） | — |

## 第 7 章 有向图

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 7.2 | 有向图、入度 / 出度、反图 | `include/graph/graph.hpp` |
| 7.3.2 | Tarjan 强连通分量 | `algo/ch07_digraph/tarjan_scc.cpp` |
| 7.3.2 | Kosaraju 强连通分量 | `algo/ch07_digraph/kosaraju.cpp` |
| 7.3.2 | 缩点 + DAG 最长路 | `algo/ch07_digraph/condensation.cpp` |
| 7.4.2 | DAG 最短路 / 最长路 / 拓扑序 | `algo/ch07_digraph/dag_shortest_path.cpp` |
| 7.4.2 | 传递闭包 | `algo/ch07_digraph/transitive_closure.cpp` |
| 7.5.2 | Ford-Fulkerson | `algo/ch07_flow/ford_fulkerson.cpp` |
| 7.5.2 | Edmonds-Karp | `algo/ch07_flow/edmonds_karp.cpp` |
| 7.5.2 | 最小割 | `algo/ch07_flow/min_cut.cpp` |
| 7.5.2 | 二分图匹配转最大流 | `algo/ch07_flow/bipartite_matching_flow.cpp` |
| 7.5.2 | 点容量最大流（拆点） | `algo/ch07_flow/vertex_capacity.cpp` |

## 第 8 章 独立、覆盖和支配

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 8.1.2 | 极大边独立集 | `algo/ch08_indep_cover/maximal_matching.cpp` |
| 8.1.2 | 最小边覆盖 | `algo/ch08_indep_cover/min_edge_cover.cpp` |
| 8.2.2 | 最大点独立集近似 | `algo/ch08_indep_cover/max_independent_set_approx.cpp` |
| 8.2.2 | 最小点覆盖 2-近似 | `algo/ch08_indep_cover/vertex_cover_approx.cpp` |
| 8.2.2 | 最小点支配集贪心近似 | `algo/ch08_indep_cover/min_dominating_set_approx.cpp` |
| 8.2.2 | 树上最小支配集 | `algo/ch08_indep_cover/min_dominating_set_tree.cpp` |

## 第 9 章 染色

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 9.1.2 | 二分图 Δ-边染色 | `algo/ch09_coloring/bipartite_edge_coloring.cpp` |
| 9.1.2 | Vizing Δ+1 边染色 | `algo/ch09_coloring/vizing_edge_coloring.cpp` |
| 9.2.2 | 贪心点染色（编号 / WP / DSATUR） | `algo/ch09_coloring/greedy_coloring.cpp` |
| 9.2.2 | 精确色数（回溯 + DSATUR） | `algo/ch09_coloring/chromatic_number.cpp` |

## 第 10 章 平面

| 节 | 算法 | 文件 |
| :--- | :--- | :--- |
| 10.1.2 | 欧拉公式必要条件 | `algo/ch10_planar/planarity_necessary.cpp` |
| 10.1.2 | 平面性判定（DMP） | `algo/ch10_planar/planarity_dmp.cpp` |
| 10.1.2 | 平面嵌入 / 面遍历 | `algo/ch10_planar/planar_embedding.cpp` |
| 10.2 | 面的染色（对偶图） | `algo/ch10_planar/face_coloring.cpp` |
