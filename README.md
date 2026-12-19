# 图论与算法 OJ 大作业（C++17）

本仓库是《图论与算法》（程龚 编著，清华大学出版社）全书算法的 C++17 实现：
第 1–10 章涉及的全部算法（**旅行商问题 TSP 除外**），外加 **Bellman-Ford、Johnson、Floyd** 三种最短路。
每个算法都是独立的可执行程序：**从标准输入读图，向标准输出打印结果**，配套测试数据与一键编译 / 判题脚本。

> 当前进度：**57 个算法，177 组测试全部通过**，逐节对照见 [`docs/CHECKLIST.md`](docs/CHECKLIST.md)。

---

## 0. 30 秒上手

```bash
git clone https://github.com/PartlowDean/graph-oj.git
cd graph-oj
python run_all.py
```

预期最后两行：

```text
------------------------------------------------------------------------
测试用例: 177 通过, 0 失败, 共 177
结果: ALL PASS
```

退出码 `0` 表示全部通过，`1` 表示有失败，可直接接进 CI。

---

## 1. 环境要求

| 依赖 | 版本 | 说明 |
| :--- | :--- | :--- |
| g++ | ≥ 9（支持 `-std=c++17`） | 唯一必需项；MSYS2 / MinGW-w64 / Linux 均可 |
| Python | ≥ 3.8 | 只用于跑测试脚本，**只用标准库**，无需 pip 安装任何东西 |

- Windows：MSYS2 安装 `mingw-w64-x86_64-gcc`，把 `...\mingw64\bin` 加进 `PATH`。
- macOS：`xcode-select --install` 或 `brew install gcc`。
- Ubuntu / Debian：`sudo apt install g++ python3`。
- 编译器不是 `g++` 时：`CXX=clang++ python run_all.py`。

---

## 2. 目录结构

```text
graph-oj/
├── README.md                  # 本文件：环境、命令、算法索引、I/O 规范
├── run_all.py                 # 一键编译 + 判题（核心运行脚本）
├── run_all.ps1 / run_all.sh    # Windows / Linux 薄封装
├── include/graph/             # 面向对象基础类
│   ├── graph.hpp              #   Graph / DiGraph
│   ├── weighted_graph.hpp     #   WeightedGraph / WeightedDiGraph
│   ├── dsu.hpp                #   DisjointSet 并查集
│   ├── flow.hpp               #   MaxFlow（Ford-Fulkerson / Edmonds-Karp / 最小割）
│   ├── matching.hpp           #   Blossom（一般图最大匹配）
│   └── planarity.hpp          #   Planarity（DMP 平面性判定 / 面表）
├── algo/                      # 每个 .cpp 一个算法，目录按教材章节编号
├── tests/                     # 与 algo/ 同构的测试数据：NN.in / NN.out（或 check.py 特判）
└── docs/
    ├── CHECKLIST.md           # 教材逐节算法对照表
    ├── HINTS.md               # 算法思路笔记
    └── GITHUB_GUIDE.md        # 发布到 GitHub 的操作手册
```

**命名约定**：算法名 = `algo/` 下的相对路径去掉 `.cpp`。例如
`algo/ch06_weighted/dijkstra.cpp` → 算法名 `ch06_weighted/dijkstra`，测试在 `tests/ch06_weighted/dijkstra/`。

---

## 3. 运行脚本用法

```bash
python run_all.py                     # 编译 + 测试全部
python run_all.py --list              # 列出算法与用例数
python run_all.py --chapter ch06      # 只跑第 6 章
python run_all.py --algo dijkstra     # 按名字子串过滤
python run_all.py --build             # 只编译
python run_all.py -v                  # 失败时打印输入 / 实际输出
OJ_TIMEOUT=3 python run_all.py        # 单用例超时（秒，默认 10）
```

单跑某个算法：

```bash
g++ -std=c++17 -O2 -Iinclude algo/ch06_weighted/dijkstra.cpp -o dijkstra
./dijkstra < tests/ch06_weighted/dijkstra/01.in
```

> Windows 直接跑 `.\run_all.ps1` 可能被执行策略拦截，改用
> `powershell -ExecutionPolicy Bypass -File .\run_all.ps1` 或直接 `python run_all.py`。

---

## 4. 测试数据约定

1. 每个算法在 `algo/<章节>/<名字>.cpp`，`main()` 只做读入 → 调算法 → 输出。
2. 在 `tests/<章节>/<名字>/` 放 `01.in`、`01.out`、`02.in`、`02.out`……
3. 判题忽略行末空格、`\r\n` 差异与末尾空行，其余严格比对。
4. 答案不唯一时放 `check.py`：`python check.py <input> <程序输出> [期望输出]`，退出码 0 为通过。

---

## 5. 输入 / 输出通用写法

| 记号 | 含义 |
| :--- | :--- |
| **U** | 无向无权：`n m`，随后 m 行 `u v` |
| **D** | 有向无权：`n m`，随后 m 行 `u v`（u→v） |
| **WU** | 无向带权：`n m`，随后 m 行 `u v w` |
| **WD** | 有向带权：`n m`，随后 m 行 `u v w` |
| **BP** | 二分图：`nL nR m`，随后 m 行 `u v`（左 u，右 v） |
| **T** | 树：`n m`（m = n−1），随后 m 行 `u v` |

顶点编号均为 1..n；不可达距离输出 `-1`。

---

## 6. 算法索引（57 个）

### 第 1 章 图的基本概念

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 图的运算（补图/并/交/差/笛卡尔积/诱导子图） | `ch01_basic/graph_ops` | 首行 op，0..5；补图/诱导需 1 张图，其余 2 张 | `n' m'` + 边表 | O(n²)/O(m log m) |
| 同构判定（小图） | `ch01_basic/graph_isomorphism` | 两张图：`n1 m1`+边，`n2 m2`+边 | `YES`/`NO` | O(n!·n²)，n≤10 |

### 第 2 章 连通和遍历

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| DFS 连通分量 | `ch02_connectivity/dfs_components` | U | 分量数 k + k 行顶点（升序） | O(n+m) |
| 割点 + 割边 | `ch02_connectivity/cut_vertex_bridge` | U | 割点数及列表；桥数及列表 | O(n+m) |
| BFS 最短路 / 最短路树 / 多源 BFS | `ch02_connectivity/bfs_shortest` | `n m k` + 边 + k 个源点 | 第 1 行距离，第 2 行父节点 | O(n+m) |
| 树的直径（两次 BFS） | `ch02_connectivity/tree_diameter` | T | 直径长度 + 一条直径路径 | O(n) |
| 树的重心 | `ch02_connectivity/tree_centroid` | T | 个数 + 重心编号 | O(n) |

### 第 3 章 圈和遍历

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 生成森林（BFS 树） | `ch03_cycles/spanning_forest` | U | 边数 + 树边 | O(n+m) |
| 最小环（girth） | `ch03_cycles/girth` | U | 最短圈长度，无圈输出 -1 | O(nm) |
| 二分图判定（2-染色） | `ch03_cycles/bipartite_check` | U | `YES`/`NO`，YES 时附染色 | O(n+m) |
| 欧拉路 / 欧拉回路（Hierholzer） | `ch03_cycles/euler_trail` | `dir n m` + 边（dir=0 无向，1 有向） | `NONE` 或顶点序列 | O(n+m) |
| 哈密尔顿回路（状压 DP / 回溯） | `ch03_cycles/hamiltonian` | U | `YES`+回路 或 `NO` | O(2ⁿn²)，n≤20 为 DP |

### 第 4 章 连通度

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 点双连通分量（块） | `ch04_connectivity/biconnected_components` | U | 块数 + 每块顶点 | O(n+m) |
| 块割点树 | `ch04_connectivity/block_cut_tree` | U | 块列表 + 割点及其所属块 | O(n+m) |
| 边双连通分量 | `ch04_connectivity/bridge_connected_components` | U | 分量数 + 顶点 | O(n+m) |
| 边连通度 λ、点连通度 κ | `ch04_connectivity/connectivity` | U | `λ κ` | 多次最大流 |
| 全局最小割（Stoer-Wagner） | `ch04_connectivity/stoer_wagner` | WU | 最小割容量 | O(n³) |

### 第 5 章 匹配

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 匈牙利算法（二分图最大匹配） | `ch05_matching/hungarian` | BP | 匹配数 + 匹配边 | O(nL·m) |
| Hopcroft-Karp | `ch05_matching/hopcroft_karp` | BP | 匹配数 + 匹配边 | O(m√n) |
| 花算法（一般图最大匹配） | `ch05_matching/blossom` | U | 匹配数 + 匹配边 | O(n³) |
| 二分图完美匹配判定 | `ch05_matching/bipartite_perfect_matching` | BP | `YES`/`NO` | O(nL·m) |
| 带权完美匹配（KM） | `ch05_matching/km` | `n m` + m 行 `u v w`（n×n） | 最大权值 + 匹配边，或 `NO PERFECT MATCHING` | O(n³) |
| König 最小点覆盖构造 | `ch05_matching/konig_vertex_cover` | BP | 覆盖数 + `L u`/`R v` | O(nL·m) |

### 第 6 章 赋权图

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| Dijkstra | `ch06_weighted/dijkstra` | `n m s` + WU | n 个距离 | O((n+m)log n) |
| Bellman-Ford | `ch06_weighted/bellman_ford` | `n m s` + WD | n 个距离，或 `NEGATIVE CYCLE` | O(nm) |
| Floyd-Warshall | `ch06_weighted/floyd` | WD | n×n 距离矩阵，或 `NEGATIVE CYCLE` | O(n³) |
| Johnson | `ch06_weighted/johnson` | WD | n×n 距离矩阵，或 `NEGATIVE CYCLE` | O(nm log n) |
| Prim | `ch06_weighted/prim` | WU | 总权值 + 树边，不连通 `-1` | O((n+m)log n) |
| Kruskal | `ch06_weighted/kruskal` | WU | 总权值 + 树边，不连通 `-1` | O(m log m) |
| 最小生成森林 | `ch06_weighted/mst_forest` | WU | 总权值 + 所有树边 | O(m log m) |
| 次小生成树 | `ch06_weighted/second_mst` | WU | 次小权值，不存在 `-1` | O(mn) |
| 中国邮递员（无向） | `ch06_weighted/chinese_postman` | WU | 总长度 + 顶点数 + 回路 | 状压匹配，O(2^|T|) |
| 中国邮递员（有向） | `ch06_weighted/chinese_postman_directed` | WD | 总长度 + 顶点数 + 回路，无解 `NONE` | 最小费用流 + Hierholzer |

### 第 7 章 有向图

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| Tarjan 强连通分量 | `ch07_digraph/tarjan_scc` | D | 分量数 + 顶点 | O(n+m) |
| Kosaraju 强连通分量 | `ch07_digraph/kosaraju` | D | 分量数 + 顶点 | O(n+m) |
| 缩点 + DAG 最长路 | `ch07_digraph/condensation` | D | 分量数、DAG 边数及边、最长链 | O(n+m) |
| DAG 最短路 / 最长路 / 拓扑序 | `ch07_digraph/dag_shortest_path` | `n m s` + WD | 拓扑序、最短路、最长路 | O(n+m) |
| 传递闭包 | `ch07_digraph/transitive_closure` | D | n×n 的 0/1 矩阵 | O(n³/64) |
| 最大流（Ford-Fulkerson） | `ch07_flow/ford_fulkerson` | `n m s t` + m 行 `u v c` | 最大流值 | O(mf) |
| 最大流（Edmonds-Karp） | `ch07_flow/edmonds_karp` | 同上 | 最大流值 | O(VE²) |
| 最小割（S 侧 + 割边） | `ch07_flow/min_cut` | 同上 | 最大流、S 集合、割边 | 同最大流 |
| 二分图匹配转最大流 | `ch07_flow/bipartite_matching_flow` | BP | 匹配数 + 匹配边 | 同最大流 |
| 点容量最大流（拆点） | `ch07_flow/vertex_capacity` | `n m s t`，n 个点容量，m 行 `u v c` | 最大流值 | 同最大流 |

### 第 8 章 独立、覆盖和支配

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 极大边独立集 | `ch08_indep_cover/maximal_matching` | U | 匹配数 + 边 | O(n+m) |
| 最小边覆盖（= n − 最大匹配） | `ch08_indep_cover/min_edge_cover` | U | 边数 + 边，含孤立点输出 `-1` | O(n³) |
| 最大点独立集近似 | `ch08_indep_cover/max_independent_set_approx` | U | 点数 + 顶点 | O(n³) |
| 最小点覆盖 2-近似 | `ch08_indep_cover/vertex_cover_approx` | U | 点数 + 顶点 | O(n+m) |
| 最小点支配集贪心近似 | `ch08_indep_cover/min_dominating_set_approx` | U | 点数 + 顶点 | O(n³) |
| 树上最小支配集（DP） | `ch08_indep_cover/min_dominating_set_tree` | T | 最小值 + 顶点 | O(n) |

### 第 9 章 染色

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 二分图 Δ-边染色 | `ch09_coloring/bipartite_edge_coloring` | BP | Δ + m 条边颜色 | O(mΔ) |
| Vizing Δ+1 边染色 | `ch09_coloring/vizing_edge_coloring` | U | Δ+1 + m 条边颜色 | O(m(n+Δ²)) |
| 贪心点染色（编号 / Welsh-Powell / DSATUR） | `ch09_coloring/greedy_coloring` | `n m mode` + 边 | 颜色数 + 顶点颜色 | O(n²+m) |
| 精确色数（回溯 + DSATUR） | `ch09_coloring/chromatic_number` | U | χ + 顶点颜色 | 指数 |

### 第 10 章 平面

| 算法 | 文件 | 输入 | 输出 | 复杂度 |
| :--- | :--- | :--- | :--- | :--- |
| 欧拉公式必要条件 | `ch10_planar/planarity_necessary` | U | `NO` 或 `MAYBE` | O(n+m) |
| 平面性判定（DMP 路径添加） | `ch10_planar/planarity_dmp` | U | `YES`/`NO` | O(n²) |
| 平面嵌入（面表） | `ch10_planar/planar_embedding` | U（2-连通平面图） | 面数 + 每个面的顶点序列，非平面 `NO` | O(n²) |
| 面的染色（对偶图 + 回溯） | `ch10_planar/face_coloring` | `f` + f 行面边界 `k v1..vk` | 颜色数 + f 个颜色 | 指数，≤ 5 色 |

---

## 7. 面向对象设计

| 类 | 文件 | 职责 |
| :--- | :--- | :--- |
| `gta::Graph` | `include/graph/graph.hpp` | 无向图：邻接表 + 边表、度、关联边 |
| `gta::DiGraph` | 同上（继承 `Graph`） | 有向图：单向边、入度、`reverse()` |
| `gta::WeightedGraph` / `WeightedDiGraph` | `include/graph/weighted_graph.hpp` | 带权图 |
| `gta::DisjointSet` | `include/graph/dsu.hpp` | 并查集（路径压缩 + 按秩合并） |
| `gta::MaxFlow` | `include/graph/flow.hpp` | 残量图、FF/EK、最小割 |
| `gta::Blossom` | `include/graph/matching.hpp` | 一般图最大匹配（带花树） |
| `gta::Planarity` | `include/graph/planarity.hpp` | DMP 平面性判定与面表 |
| 各算法类 | `algo/**` | 构造时接收图，`run()` 返回结果，不碰 I/O |

**算法与 I/O 分离**：`main()` 只负责读入建图、调用求解器、打印；算法类不出现 `cin/cout`，
可被单元测试直接调用、被其他算法复用（例如 `second_mst` 复用 Kruskal、`min_edge_cover` 复用 `Blossom`）。

---

## 8. 已知限制

- `graph_isomorphism`：只对小图（n ≤ 10）枚举置换；n > 10 直接输出 `YES`，仅作演示。
- `hamiltonian`：n ≤ 20 用状压 DP；更大规模用回溯，最坏指数级。
- `chromatic_number` / `face_coloring`：精确搜索，规模大时会慢。
- 中国邮递员无向版：奇点数 > 20 时状压 DP 不适用。
- 最大流为 Ford-Fulkerson / Edmonds-Karp（教材 7.5.2），未实现 Dinic。

---

## 9. 参考

- 程龚.《图论与算法》. 清华大学出版社, 2024. ISBN 9787302660439.
- 教材勘误与课件：<http://ws.nju.edu.cn/gtabook>
