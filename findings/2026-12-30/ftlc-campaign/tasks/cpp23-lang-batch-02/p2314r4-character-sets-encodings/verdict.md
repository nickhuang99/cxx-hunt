# p2314r4-character-sets-encodings — 支持

**判定：支持**

- **规范**：P2314R4（Character sets and encodings）；cppreference `language/charset.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/charset.html`：`The standard names of some character sets are changed in C++23 via P2314R4`，引入 translation character set）。
- **为什么引入**：C++23 前标准里“basic source character set / basic execution character set”等命名混乱且与编码脱节；P2314R4 重命名为 basic character set / basic literal character set / translation character set，并明确 translation character set 含全部 Unicode 码点+未分配标量（从而 UCN 标识符与 UTF-8 源文本合法）。
- **用例**：`case.cpp`：UTF-8 源里的 UCN 标识符 `int café` / `int π`、字符串里的 `\u00e9` / `\U0001F600`、`u8"abc\u00e9"`、`'\u0041'` 与遍历 UTF-8 字符串；`probe_ucn_ident.cpp` 再测 UCN 标识符直用。
- **实测**（-std=c++23 -O0）：case.cpp 与 probe_ucn_ident.cpp 均 gcc=0 clang=0 ftlc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。
- **判定：支持**（三方一致）。
