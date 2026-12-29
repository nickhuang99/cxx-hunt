# p0061r1-has-include — DIFF

**判定：DIFF**

- **规范**：P0061R1（`__has_include` in preprocessor conditionals）；cppreference `preprocessor/conditional.html`。
- **为什么引入**：让预处理器能按头文件是否存在选择分支（可选依赖、平台探测），取代手工 configure 宏。
- **正例**：`case.cpp` 覆盖 `#if __has_include(<cstdio>)`、缺失头（引号形式）为 0、由宏展开的 `__has_include(NC)`、以及与 `!`/`&&` 组合的 `#elif`。三方 cc=0，run rc=0，输出逐字节相同：`cstdio=1 missing=0 macro_hdr=1 combo=1`（md5 8bcba879f6e3b045b7c64c23e1daf239）。`edge/e16_hi_defined.cpp`：`#if defined(__has_include)` 三方均输出 1。
- **反例（DIFF）**：三种非法写法，gcc 16.2 / clang 23.1.7 均拒绝（cc=1），ftlc 0.5.5 全部接受（cc=0，按 0 处理不报错）：
  1. `repro_two_args.cpp`: `#if __has_include(<cstdio>, "x.h")` — gcc `missing ')' after '__has_include' operand` / clang `missing ')' after '__has_include'`；ftlc rc=0（求值为 0）。
  2. `repro_no_args.cpp`: `#if __has_include()` — gcc `operator '__has_include' requires a header-name` / clang `expected "FILENAME" or <FILENAME>`；ftlc rc=0（求值为 0）。
  3. `repro_bare.cpp`: `#if __has_include`（缺括号）— gcc `missing '(' before '__has_include' operand` / clang `missing '(' after '__has_include'`；ftlc rc=0（求值为 0）。
  源码线索（/tmp/rysana-os-ftlc-04df8fc/src/front/preprocess.cpp:2883-2905）：该分支对所有 `has_query` 的标识符只在下一 token 为 `(` 时进入，括号内用 `for (d=1; ...)` 累计参数直到匹配的 `)`，多余 token 直接拼进 `arg` 不报错；缺 `(` 时则落入普通标识符路径被当作未定义宏求值为 0。
- **判定：DIFF**（有效用法三方一致；非法写法 ftlc 接受而 gcc=clang 拒绝 → 候选 bug，见 issue-draft.md）。
