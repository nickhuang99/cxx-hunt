# p2615r1-meaningful-exports — 判定: ftlc-unsupported

**特性**：P2615R1 Meaningful exports（DR20）。**为什么引入**：C++20 要求 export-declaration 必须「引入至少一个名字」，导致 `export static_assert(...)`、`export {}`、`export using namespace n;`、`export ;` 等本应有意义的导出写法被误判非法；P2615R1 删掉该要求（[module.interface]/3-4，ISO 草案本地 `modules.tex:233-239`；cppreference `language/attributes.html` 之外的 module 条目、`compiler_support/23.html`），仍禁止导出匿名命名空间或内部链接名字。

**正例 case.cpp**（模块接口单元，`-c` 编译；gcc 需加 `-fmodules-ts`）：
- gcc 16.2.0 cc=0，clang 23.1.7 cc=0（`export {}` / `export static_assert(true)` / `export ;` / `export namespace n {}` / `export using namespace n;` 均接受）。
- ftlc 0.5.5 cc=1：`error: FTLC does not support C++ modules other than `import std;`` → 整个特性建立于 module interface（export-declaration 只能出现在模块接口单元），ftlc 明确不支持。
- 负例 neg_unnamed_ns.cpp：`export namespace {}` gcc/clang 均 cc=1（gcc `exporting unnamed namespace` / clang `anonymous namespaces cannot be exported`）；ftlc 也是 cc=1 但原因是 modules 不支持。
- 负例 ext_internal_linkage.cpp（`namespace { int hidden; } export int hidden;`）：gcc=0 clang=0（gcc/clang 未诊断该写法，各自宽松）；ftlc=1（modules 不支持）。

**判定：ftlc-unsupported**（documented：ftlc 只支持 `import std;`，不支持任何 C++ 模块；不是 DIFF 候选 bug，但记录了 ftlc 无法验证 P2615R1）。
