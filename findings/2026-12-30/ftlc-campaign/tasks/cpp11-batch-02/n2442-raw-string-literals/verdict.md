# n2442-raw-string-literals — Raw string literals (N2442) — DIFF

**判定：DIFF**（正例三方一致；唯一偏离为 `u8R"(...)"` 类型 = known #16，不重开）

- **规范/文档**：N2442；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/string_literal.html`（Raw string literals 节）。
- **为什么引入**：C++03 写正则/HTML/JSON/路径字面量需转义每个 `\`、`"`；N2442 的 `R"(...)"` / `R"delim(...)delim"` 原样保留内容（结束标记 `)`+delim 才终止），换行保留，定界符 ≤16 字符。
- **正面用例**：`case.cpp`：无转义 `R"(a\nb\t"quoted"\\)"`（len=16 原样）、自定义定界符含 `)"` 的 `R"delim(line with )" inside)delim"`（len=19）、多行 raw（len=18, nl=1）、定界符带换行 `R"x(\n)x"`（len=1）、空 raw（len=0）、与普通字面量拼接（len=9）。
  三方 cc=0，run rc=0，输出逐字节相同（md5 165ca39d4c4e332790ff2fc80875a8ec）。
- **反例/边界**：
  - `ext_delim_bad_char.cpp`（定界符含空格）三方 cc=1 拒 — 一致。
  - `ext_delim_too_long.cpp`（定界符 17 字符 > 16 上限）三方 cc=1 拒 — 一致。
  - `ext_unterminated.cpp`（未闭合 raw）三方 cc=1 拒 — 一致。
  - `ext_paren_depth.cpp`（`R"((nested))"` len=8）三方 cc=0 run=0 输出 8 — 一致。
  - `ext_wide_raw.cpp`/`ext_wide_raw2.cpp`（`LR"(hi\n)"` 的 sizeof/字节 `8 110`；`LR"(hi)"`/`uR"(hi)"` 的 `12 6`）三方 cc=0，输出一致。
  - **DIFF（known #16）**：`repro_u8raw_ptr.cpp` / `ext_u8raw.cpp` / `ext_u8raw_type.cpp` — `u8R"(hi)"`：gcc/clang cc=0 run=0 输出 `3 104`；**ftlc cc=1** `cannot convert 'u8R' from 'const char8_t[3]' to 'const char*'`，且 `ext_u8raw_type.cpp` 显示 ftlc 下 `decltype(s[0])` 是 `char8_t`（`is_same<char>::value=0`）。同 **known #16**（by design）+ open #1215 → 不重开、不新建。
- **FTM**：`__cpp_raw_strings` 三方均 200710L。
- **查重**：见 `dedup-search.txt`（`u8R raw string` 0；`char8_t` 4 条含 #16/#1215/#701）→ 归 known #16。
- **判定：DIFF**（归 known #16，`issue-draft.md` 写明 no new issue）。
