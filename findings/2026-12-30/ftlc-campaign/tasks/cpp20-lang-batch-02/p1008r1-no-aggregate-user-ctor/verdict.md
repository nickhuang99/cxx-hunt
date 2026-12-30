# p1008r1-no-aggregate-user-ctor — 判定: 支持

**feature**: Prohibit aggregates with user-declared constructors
**paper**: P1008R1

**特性**：P1008R1「Prohibit aggregates with user-declared constructors」（C++20）。**为什么引入**：任何用户声明构造函数都使类不再是聚合（cppreference `language/aggregate_initialization.html`）。

**case.cpp**：`is_aggregate_v` 检查：Agg(1) / Ctor(declared default=0) / Del(deleted ctor=0) / CtorUser(0) — 三方 cc=0 run=0，输出 `1 0 0 0 1 2`（md5 def10667b261de7cd382daf33fc6a54f）一致。

**反例 neg_not_aggregate.cpp**（对非聚合做聚合初始化 `Ctor c{1,2}`）三方都 cc=1 拒绝。

**判定：支持**。
