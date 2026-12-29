# p2334r1-elifdef-elifndef — 支持

**判定：支持**

- **规范**：P2334R1（#elifdef and #elifndef）；cppreference `preprocessor/conditional.html`；ISO 草案 `cxx-2026-12-02/cpp.pre.html`（`# elifdef identifier new-line group_opt` / `# elifndef identifier new-line group_opt`）。
- **为什么引入**：`#ifdef`/`#ifndef` 有配对，但条件链里只能用 `#elif defined(X)`，写法冗长且易错；C++23 增加 `#elifdef NAME` / `#elifndef NAME`。
- **用例**：`case.cpp` 覆盖 `#elifdef FEATURE_A`（定义 → 命中）与 `#elifndef FEATURE_B`（未定义 → 命中），以及未命中时回退 `#else`。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_rc=0，三方输出相同（md5 14096d7589c687f4bcc85a4844c3c0bb，`r=1 q=10`）。
- **反例**：`ext_elifdef_after_else.cpp`（`#else` 之后出现 `#elifdef`）：gcc_cc=1 clang_cc=1 ftlc_cc=1，三家均报 `#elifdef after #else`。无 FTM。
- **判定：支持**。
