# p2316r2-consistent-char-literal-encoding — 支持

**判定：支持**

- **规范**：P2316R2（Consistent character literal encoding）；cppreference `language/character_literal.html` / `language/charset.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/character_literal.html`：`the corresponding code point from ordinary literal encoding (since C++23)`）。
- **为什么引入**：C++20 前普通字符字面量的值由实现定义（可能依赖 narrow/wide 执行字符集与有符号性）；P2316R2 让普通字符字面量（含 `#if` 里的）一律等于 ordinary literal encoding 的码点、非负、且与执行字符集一致（`'a' == 97` 这类）。
- **用例**：`case.cpp` 同时在 `#if` 预处理期与运行期检查：`'a' == 97`、`'a' == '\x61'`、`'\x7f' > 0`（非负）、`'A'+1 == 'B'`、`static_assert(a == 97)`、`'0'==48 && '9'==57`。
- **实测**（-std=c++23 -O0）：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 全部 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e`（空 stdout）逐字节相同。
- **判定：支持**（三方一致）。
