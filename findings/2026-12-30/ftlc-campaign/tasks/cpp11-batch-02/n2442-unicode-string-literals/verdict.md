# n2442-unicode-string-literals — Unicode string literals (N2442) — DIFF

**判定：DIFF**（正例三方一致，但有两个 ftlc 偏离）（1）`u8"..."` 在 `-std=c++11` 被当作 `const char8_t[]`（已知 **#16**，closed by design，不重开）；（2）`char16_t` 字符字面量 `u'\U0001F600'` 不可编码却 ftlc 接受 → 新候选 bug（issue-draft.md）

- **规范/文档**：N2442；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/string_literal.html`、`/language/character_literal.html`、`/language/punctuators.html`。
- **为什么引入**：C++03 只有窄字符串与 `wchar_t`（宽度实现依赖，1/2/4 字节），无法可移植写 Unicode；N2442 引入 `u8""`（UTF-8，C++11/14/17 类型为 `const char[]`，C++20 起 char8_t）、`u""`（`char16_t[]`，UTF-16）、`U""`（`char32_t[]`，UTF-32），以及 `u'x'`/`U'x'` 字符字面量。
- **正面用例**：`case.cpp` 覆盖：`u8"h\u00e9llo"`（UTF-8 编码 héllo，len=6 字节）、`u"CJK \u4e2d"`（UTF-16 码元 0043 004a 004b 0020 4e2d 0000）、`U"smile \U0001F600"`（UTF-32 含 0001f600）、`L"wide \u00e9"`、`char16_t`/`char32_t` 尺寸、`u""[0]`/`U""[0]` 的 sizeof。
  三方 cc=0，run rc=0，输出逐字节相同（md5 1201184c85959f79547cd943816a27ca）；`u8` 与 `u`/`U`/`L` 的字节序列三方一致。
- **反例/边界**：
  - `ext_concat_conflict.cpp`（`u8"a" u"b"` 冲突编码前缀拼接）三方 cc=1 拒 — 一致。
  - `ext_bad_escape.cpp`（`u"\uD800"` 代理项 escape）三方 cc=1 拒 — 一致。
  - `ext_u16_type.cpp`/`ext_u8_literal.cpp`（`sizeof(u"A"[0])==2`、`sizeof(U"A"[0])==4`、`sizeof(u8"ab")==3`）三方 cc=0，输出 `2 4` / `3` — 一致。
  - **DIFF-1（known #16）**：`ext_u8ptr.cpp` / `repro_u8_ptr.cpp` — `const char* p = u8"hi";`（C++11 下 `u8"hi"` 应为 `const char[3]`）：gcc/clang cc=0 run=0 输出 `3 104`，**ftlc cc=1** `error: cannot convert 'u8' from 'const char8_t[3]' to 'const char*'`。同族 #16 已于 2026-12-26 closed，维护者回复 "By design: FTLC compiles C++ as C++23 today. u8 literals are char8_t."；另有 open #1215（`u8'a'` 字符字面量）覆盖同类。按约束「已知 issue 不重开」，record: known #16 (+#1215)。
  - **DIFF-2（新候选）**：`repro_char16_surrogate.cpp` / `ext_char16_surrogate.cpp` — `const char16_t c = u'\U0001F600';`（码点 U+1F600 超出单 UTF-16 码元 0xFFFF）。gcc 16.2.0 `error: character not encodable in a single code unit`（cc=1），clang 23.1.7 `error: character too large for enclosing character literal type`（cc=1），**ftlc 0.5.5 cc=0** 编译通过，运行输出 `f600`（截成 16 位）。cppreference character_literal：`u'c-char'` 的码点必须可用单个 UTF-16 code unit 表示；否则 ill-formed。
- **FTM**：`__cpp_unicode_literals` 三方均 200710L；`__cpp_unicode_characters` ftlc=201411L vs gcc/clang=200704L（值更新但不在标准值表，属已知 #701 类，不另报）。
- **查重**（GitHub API 2026-12-30）：`char8_t` → 4 hits（#1215 open、#1136、#16 closed、#701）；`u8 literal type` → #1215/#16/#701；`char16_t character` → 1 hit（#1053 filesystem，无关）；`char16_t literal` → 0 hits；`character too large` → 2 hits（#541/#67，无关）。DIFF-2 无重复 issue；DIFF-1 已有 #16/#1215。
- **判定：DIFF**。
