# n2442-raw-string-literals — Raw string literals (N2442) — DIFF

**判定：DIFF**（正例三方一致；唯一偏离是 `u8R"(...)"` 在 `-std=c++11` 下被当 char8_t — **known #16**，不重开）

- **规范/文档**：N2442；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/string_literal.html`（`Raw string literals` 节）。
- **为什么引入**：C++03 写正则/HTML/JSON/路径字面量需要把每个 `\`、`"` 转义，可读性差且易错；N2442 的 `R"(...)"` / `R"delim(...)delim"` 原样保留内容（除外的只有 `)`+delim 结束标记），换行保留，定界符 ≤16 字符。
- **正面用例**：`case.cpp`：无转义的 `R"(a\nb\t"quoted"\\)"`（len=16 原样反斜杠）、自定义定界符内含 `)"` 的 `R"delim(line with )" inside)delim"`（len=19）、多行 raw（含 \n，len=18）、定界符带换行 `R"x(\n)x"`（len=1）、空 raw `R"()"`、与普通字面量拼接 `"abc" R"(def)" "ghi"`（len=9）、转义字符字面量对照。
  三方 cc=0，run rc=0，输出逐字节相同（md5 165ca39d4c4e332790ff2fc80875a8ec）。
- **反例/边界**：
  - `ext_delim_bad_char.cpp`（定界符含空格）三方 cc=1 拒 — 一致。
  - `ext_delim_too_long.cpp`（定界符 17 字符，上限 16）三方 cc=1 拒 — 一致。
  - `ext_unterminated.cpp`（未闭合 raw）三方 cc=1 拒 — 一致。
  - `ext_paren_depth.cpp`（`R"((nested))"` 花括号嵌套 len=8）三方 cc=0 run=0 输出 8 — 一致。
  - `ext_wide_raw.cpp` / `ext_wide_raw2.cpp`（`LR"(hi\n)"`、`uR"(hi)"` 的 sizeof 与字节）三方 cc=0，输出 `8 110` / `12 6` — 一致。
  - `ext_u8raw.cpp` / `ext_u8raw_type.cpp` / `repro_u8raw_ptr.cpp`（**DIFF，known #16**）：`u8R"(hi)"` 的 `decltype(s[0])` 在 ftlc 是 `char8_t`（`is_same<char8_t>`=1）且 `const char* p = u8R"(hi)";` 被 ftlc 拒（cc=1 `cannot convert 'u8R' from 'const char8_t[3]' to 'const char*'`）；gcc/clang 在 `-std=c++11` 下 cc=0 run=0 输出 `3 104`（`u8R` 是 `const char[3]`）。同 #16（u8 字面量统一 char8_t，closed by design），见 n2442-unicode-string-literals/verdict.md。
- **FTM**：`__cpp_raw_strings` 三方均 = 200710L。
- **查重**（GitHub API 2026-12-30）：`u8R raw string` → 0；`u8 string literal char8_t` → #701；`char8_t` → #1215/#1136/#16/#701。无新 issue（DIFF 归 #16）。
- **判定：DIFF**（归 known #16，不重开；issue-draft.md 写明 known）。
