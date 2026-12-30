# n2535-inline-namespaces — 支持

**Feature**: Inline namespaces — N2535 — ISO C++11 [namespace.def]/4（inline namespace members 可见于 enclosing namespace）
**Why introduced**: 库版本化（同名 API 多版本共存），版本 namespace 的成员自动提升到外层，`Lib::f` 与 `Lib::v1::f` 同指一个实体。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/namespace.html`（"inline namespace (since C++11)"）；cxx-2026-12-02 [namespace.def]。

## 用例（穿透）
- `case.cpp`：inline namespace v1 的 `S` / `f()` / `tag` 无需限定经 `Lib::` 访问；`Lib::v2::f()` 限定访问共存；外层 `A::U` 用到另一个 namespace block 里 inline 的 `T`；嵌套 `C::D::E`；`&Lib::f == &Lib::v1::f` 同一实体。三方 cc=0 run=0，stdout 逐字节相同 md5 `921e3b85b8289a4cdc9ac07cdebb44f3`（`f=1 x=3 tag=10 / tag2=20 / f2=2 / y=7 / g=42 / g3=42 / same=1`）。
- `inl_adl.cpp`（ADL 对 inline namespace 模板参数，三方 md5 `162321499bbab8519690dd78d1ad8c2c`，输出 `v1|v1|v1`）；`inl_reopen.cpp`（同一 inline namespace 重复打开，md5 `f303b7d2f2b87f9e16df05e2bca7c409`）；`inl_version.cpp`（v1 inline + v2 普通，`A::v2::S` 限定解析，md5 `1dcca23355272056f04fe8bf20edfce0`）。
- 负例：`neg_inline_unnamed.cpp`（`inline namespace { … }`）—— 实测三方均 cc=0 接受（gcc/clang 均未报错；匿名 inline namespace 在标准中合法，无害）。另 `struct S { inline namespace N {...}; }`（类内 inline namespace）三方均 cc=1 拒绝（e_inl_class 探针）。

## 判定：支持
全部传播/限定/ADL/重开用例三方逐字节一致；FTM 无（__cpp_inline_namespaces 三方均未定义）。
