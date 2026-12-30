# p0961r1-structured-binding-get — 判定: 支持

**feature**: DR17: Relaxing the structured bindings customization point finding rules
**paper**: P0961R1

**特性**：P0961R1（DR17）「Relaxing the structured bindings customization point finding rules」。**为什么引入**：类继承链里有非模板成员 `get()` 时不再禁用 ADL `get<>()` 定制点；成员 get 仅在查找找到「带非类型参数的非模板函数模板」时使用（cppreference `language/structured_binding.html` DR 表 P0961R1；提案 P0961R1 原文）。

**case.cpp**：基类带非模板 `int get() const`，派生类 X 提供 ADL `template<int N> int get(const X&)`，`auto [y] = x;` 走 ADL 得到 42 — 三方 cc=0 run=0，输出 `42`（md5 50a2fabfdd276f573ff97ace8b11c5f4）一致。

**反例 neg_member_get_only.cpp**（有 tuple_size 特化、只有非模板成员 get、无 ADL get）三方均 cc=1 拒绝（`'get' was not declared` / `use of undeclared identifier 'get'` / `no matching function for call to 'get'`）。

**判定：支持**。
