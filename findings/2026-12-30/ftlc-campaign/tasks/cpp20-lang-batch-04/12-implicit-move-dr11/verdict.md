# 12-implicit-move-dr11 — 判定: 支持

**Feature 论文**: P1825R0

**引入动机与本地文档**: cppreference language/return.html「Implicit move」+ compiler_support/20.html（P1825R0 DR11）；ISO [class.copy.elision]。引入动机：局部变量、按值形参、右值引用形参在 return/throw 时隐式当作右值可移动（扩展了原来的隐式移动集合）。

case.cpp：局部变量 return、按值形参 return、右值引用形参 return（后者是 P1825 新增）—— 三方 cc=0、run_rc=0、stdout `copy|move|5 1 1 moved=1|` md5 `9a04e923ece7855fd28f351d0407e17d`（同一份移动/拷贝日志，证明右值引用形参被隐式移动）。
额外探针 n12a（`T f(T&& t){ return t; }` 返回时应走移动构造 v+100=101）：三方一致 `101`。
负例 neg_implicit_move_deleted.cpp（移动构造 deleted 的类按值形参 return）：三方 cc=1（都选到了被删除的移动构造）。

**判定：支持**（三方行为逐字节一致，含 DR11 新增的右值引用形参场景）。
