# p2071r2-named-uce — ftlc-unsupported（文档化不支持）

**判定：ftlc-unsupported**

- **规范**：P2071R2（Named universal character escapes）；cppreference `language/escape.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/escape.html`，行 `\N{ NAME } (since C++23) arbitrary Unicode character`）；FTM `__cpp_named_character_escapes`（gcc 16.2 = `202207L`，clang 23.1.7 = `202606L`）。
- **为什么引入**：`\uXXXX` 需要记码点，`\N{NAME}` 用 Unicode 字符名直接写（如 `\N{GREEK SMALL LETTER ALPHA}`），让可读的 Unicode 字符名进入普通字面量/char8_t 字面量。
- **用例**：`case.cpp` 用 `"\N{LATIN SMALL LETTER A}\N{GREEK SMALL LETTER ALPHA}"`（U+0061 + U+03B1 UTF-8 两字节 0xCE 0xB1）并断言运行输出。
- **实测**（-std=c++23 -O0）：
  - gcc 16.2.0 cc=0，run_rc=0；clang 23.1.7 cc=0，run_rc=0；两者输出一致（空 stdout，md5 `d41d8cd98f00b204e9800998ecf8427e`）。
  - ftlc 0.5.5 cc=1：`error: FTLC does not support named universal character escapes (\N{...})`，run not_run(compile failed)。
- **根因（源码）**：`src/front/lexer_raw.cpp:935-945` — `case 'N':` 遇到 `{` 直接 `fatal_unsupported(..., Unsupported::named_escapes)`（`lexer_raw.cpp:943`）。这是**故意拒绝**（`fatal_unsupported`，非崩溃）→ 归入 `ftlc-unsupported`，不是 DIFF/bug。
- **旁证**：`/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-support-matrix/lang/f18_named_uce.cpp` 同一行为（40 例矩阵）；上游 issue #701 提到 `__cpp_named_character_escapes` 宏缺失（同族，已知）。
- **判定：ftlc-unsupported**（gcc=clang 接受并运行，ftlc 明确报 does not support）。
