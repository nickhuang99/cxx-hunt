# p2362r3-remove-nonencodable-wide-lit — 支持

**判定：支持**

- **规范**：P2362R3（Remove non-encodable wide character literals and multicharacter wide character literals）；cppreference `language/character_literal.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/character_literal.html`）。
- **为什么引入**：C++23 前 `L'ab'` 或多字符宽字面量的含义由实现定义且多数实现不留；P2362R3 直接移除这种写法，保留单字符且可编码的宽字面量。
- **用例**：`case.cpp`：`L'a'`、`L'\u00e9'`、`L'é'`（UTF-8 源），断言码点；`neg_wide_multichar.cpp`：`L'ab'` 必须被拒。
- **实测**（-std=c++23 -O0）：
  - case.cpp：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 均 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。
  - neg_wide_multichar.cpp：三方 cc=1 均拒（gcc `multi-character literal cannot have an encoding prefix`；clang `wide character literals may not contain multiple characters`；ftlc `unterminated character literal` —— 报错文本不同但拒绝行为一致）。
- **判定：支持**（三方一致）。
