# Using attribute namespaces without repetition — P0028R4 — 判定：支持

- feature: `Using attribute namespaces without repetition`  paper: P0028R4
- 依据文档: cppreference `language/attributes.html`（本地 `.../en/cpp/language/attributes.html`，语法 `[[ using attribute-namespace : attribute-list ]] (since C++17)`）；ISO `[dcl.attr.grammar]`（`/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.grammar.html`：attribute-using-prefix）
- 为什么引入: 同一命名空间的多个属性无需重复写命名空间前缀，同时属性语法对未知命名空间必须容忍（被忽略）。

## 用例
`[[using gnu: always_inline]] inline int add1(int)`、`[[using gnu: noinline]]`、`[[using gnu: unused]] int unused_x`、`[[using gnu: unused]] static int unused_fn(int)`、函数内 `[[using gnu: unused]] int local_unused`。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `a27a852b2a5abfbc5937b1b7857ae432`（`5 10`）→ **支持**。
边界: `[[using clang: noinline, unused]] static int q=1;`、`[[using myns: foo, bar]] int x;`（未知命名空间被忽略）、`[[using gnu: unused, ]]` 尾逗号、两段 `[[using gnu: unused]] [[using gnu: always_inline]]` 组合 —— 三方 rc=0。
探针 `[[using gnu: unused]] int x` 在函数内 ftlc 发 unused-variable 警告而 gcc/clang 不（仅警告级，rc 一致，不影响判定）。
