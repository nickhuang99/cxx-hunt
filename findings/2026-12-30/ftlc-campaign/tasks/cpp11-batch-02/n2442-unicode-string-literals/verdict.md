# n2442-unicode-string-literals — Unicode string literals (N2442) — DIFF

**判定：DIFF**（正例三方一致；两处 ftlc 偏离）

- **规范/文档**：N2442；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/string_literal.html`、`/language/character_literal.html`、`/language/punctuators.html`。
- **为什么引入**：C++03 只有窄字符串与 `wchar_t`（宽度实现依赖）；N2442 引入 `u8""`（UTF-8，C++11/14/17 类型 `const char[]`）、`u""`（`char16_t[]`）、`U""`（`char32_t[]`），以及 `u'x'`/`U'x'` 字符字面量。
- **正面用例**：`case.cpp` 覆盖 `u8"h\u00e9llo"`（UTF-8，len=6，size=7）、`u"CJK \u4e2d"`（UTF-16 码元 0043 004a 004b 0020 4e2d 0000）、`U"smile \U0001F600"`（UTF-32 含 0001f600）、`L"wide \u00e9"`、`char16_t`/`char32_t` 尺寸、`u""[0]`/`U""[0]` 的 sizeof。
  三方 cc=0，run rc=0，输出逐字节相同（md5 1201184c85959f79547cd943816a27ca）。
- **反例/边界**：
  - `ext_concat_conflict.cpp`（`u8"a" u"b"` 冲突编码前缀拼接）三方 cc=1 拒 — 一致。
  - `ext_bad_escape.cpp`（`u"\uD800"` 代理项）三方 cc=1 拒 — 一致。
  - `ext_u16_type.cpp`/`ext_u8_literal.cpp`（`sizeof(u"A"[0])==2`、`sizeof(U"A"[0])==4`、`sizeof(u8"ab")==3`）三方 cc=0，输出 `2 4` / `3` — 一致。
  - **DIFF-1（known #16）**：`repro_u8_ptr.cpp` / `ext_u8ptr.cpp` — `const char* p = u8"hi";`：gcc/clang cc=0 run=0 输出 `3 104`，**ftlc cc=1** `cannot convert 'u8' from 'const char8_t[3]' to 'const char*'`。已知 **#16**（closed by design 2026-12-26，维护者："FTLC compiles C++ as C++23 today. u8 literals are char8_t."）+ open #1215 同族 → 按约束不重开、不新建。
  - **DIFF-2（新候选）**：`repro_char16_surrogate.cpp` / `ext_char16_surrogate.cpp` — `const char16_t c = u'\U0001F600';`：gcc `character not encodable in a single code unit`、clang `character too large for enclosing character literal type`（cc=1），**ftlc cc=0** 编译通过，运行输出 `f600`（截 16 位）。cppreference character_literal "Non-encodable characters"：`u'c-char'` 须能用单个 UTF-16 code unit（0x0-0xFFFF）表示，否则 ill-formed。
- **FTM**：`__cpp_unicode_literals` 三方均 200710L；`__cpp_unicode_characters` ftlc=201411L vs gcc/clang=200704L（值差，属已知 #701 类，不另报）。
- **查重**：见 `dedup-search.txt` — DIFF-1 已有 #16/#1215；DIFF-2 无重复（`char16_t character` 1 条无关、`char16_t literal` 0、`character too large` 2 条无关）→ `issue-draft.md`。
- **判定：DIFF**。
