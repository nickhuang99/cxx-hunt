# p1854r4-nonencodable-string — P1854R4 DR98: Making non-encodable string literals ill-formed

**判定：DIFF**

- **规范依据**：P1854R4（DR，C++98 起追溯）；ISO 草案 [lex.string] `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.string.html`；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/string_literal.html`（CWG 表 P1854R4 行：普通/宽字符串字面量含不可编码字符 → ill-formed）
- **为什么引入**：C++98 起含不可编码字符的普通/宽字符串字面量只是 conditionally-supported；P1854R4 把它在 C++26 变为 ill-formed，消除实现差异。
- **正例** `case.cpp`：`"\u00e9\x41"` 普通字符串两字节 UTF-8 `C3 A9` + `A`，三方 cc=0、run_rc=0、stdout `195 169`（md5 `0d315c1cd261d94fa6e88e32f397ad01`）一致。
- **反例（DIFF）** `neg_surrogate.cpp` / `min.cpp`：`char s[] = "\uD800";`——代理项码点不是合法 UCN、也不可编码。
  gcc 16.2：`error: \uD800 is not a valid universal character`（cc=1）；clang 23.1.7：`error: invalid universal character`（cc=1）；**ftlc 0.5.5 cc=0**（接受）。
- **根因方向**：ftlc 词法器对 UCN 码点不做代理项/可编码性检查（与 P2621R3 不完整 UCN 同一类放宽）。
- **关联**：GitHub 搜索 `surrogate` 命中既有 **#1246**（open）："C++11: char16_t character literal outside BMP (u'\U0001F600') accepted"——同样是字符/UCN 可编码性检查缺失，属同一家族但不同字面量种类（char16_t 字符 vs 普通字符串内代理项）。`surrogate+string` 查重仅 1 条无关命中（#771）。
- **结论**：正例=支持，ftlc 收非法不可编码字面量 → **DIFF（候选 bug）**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
