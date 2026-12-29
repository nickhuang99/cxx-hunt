# [[maybe_unused]] attribute — P0212R1 — 判定：支持

- feature: `[[maybe_unused]] attribute`  paper: P0212R1
- 依据文档: cppreference `language/attributes/maybe_unused.html`；ISO `[dcl.attr.unused]`（`/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.unused.html` 如缺则 `dcl.attr.html`：可出现在 class/typedef/变量/非静态数据成员/函数/枚举/枚举项/结构化绑定声明上，抑制 unused 警告）
- 为什么引入: 给因文档、ABI 预留或 assert 条件才使用的实体标注，消除噪声警告而不改变语义。

## 用例
`[[maybe_unused]] int global_flag`、`[[maybe_unused]] static int helper_unused(int)`、`[[maybe_unused]] int unused_local`、`[[maybe_unused]] auto lam = ...`、结构体成员 `[[maybe_unused]] int pad;`。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `8c4b6f1f20d9730c0679390f1e26eda3`（输出 `8 1 4`）→ **支持**。
（注：首版把 `[[maybe_unused]]` 放在 `struct` 关键字前 `[[maybe_unused]] struct Reserved`，clang 23 报 `misplaced attributes; expected attributes`，gcc/ftlc 收；按 cppreference 语法 `struct [[maybe_unused]] S;`，改到成员上后三方一致。该差异 gcc=ftlc ≠ clang，不计 ftlc 候选。）
另测 `namespace [[maybe_unused]] N` 三方均 rc=0。
