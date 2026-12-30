# p2558r2-basic-charset-dollar-at-grave — P2558R2 Adding @, $, and ` to the basic character set

**判定：支持**

- **规范依据**：P2558R2（C++26）；ISO 草案 [lex.charset] `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.charset.html`；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/charset.html`（basic character set 96 → 99 chars since C++26）
- **为什么引入**：C++26 把 '@'、'$'、'`' 加入基本字符集，使它们可在字符串/字符字面量里无歧义使用；'$' 也允许出现在标识符中（[lex.name] 已允许实现定义）。
- `case.cpp`：`'@'`=64、`'$'`=36、``'`'``=96（数值证实是单字符而非 multi-character 常量）+ `int dollar$id = 7;`（'$' 在标识符里），三方 cc=0、run_rc=0、stdout `64 36 96 7`（md5 `039d425c08e2c71271536cf36d50327e`）一致。
- 反例 `neg_bare_at.cpp`：`int a@b = 1;` 三方都拒（cc=1：gcc `stray '@' in program`、clang `expected ';' after top level declarator`、ftlc `unexpected character '@'`）——'@' 不在标识符字符集内。
- **结论**：三方一致 → **支持**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
