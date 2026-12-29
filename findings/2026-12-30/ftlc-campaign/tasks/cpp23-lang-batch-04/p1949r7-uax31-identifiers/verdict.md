# p1949r7-uax31-identifiers — 判定: 支持（附 gcc 侧已知缺口）

**特性**：P1949R7「C++ Identifier Syntax using Unicode Standard Annex 31」（DR98，C++23）。**为什么引入**：C++11 用码点区间枚举标识符字符，含大量未分配/装饰性字符（emoji、ZWJ/ZWNJ）；改用 UAX #31 的 XID_Start / XID_Continue 集合（Unicode 稳定属性） + NFC 规范化，避免后续 Unicode 版本改变合法性、并排除 emoji（提案 P1949R7 摘录：`int ⏰ = 0; //not valid`、`int 🕐 = 0;`、ZWJ/ZWNJ excluded）。本地：cppreference `language/identifiers.html`（XID_Start/XID_Continue）；ISO 草案 `lex.name.html`（identifier-start: XID_Start / identifier-continue: XID_Continue）。

**正例 case.cpp**（`café`、`变量`、`α_β`、`π`，含 U+00E9/U+53D8/U+03B1/U+03C0）：三方 cc=0，输出逐字节相同 `1 2 3 4`（md5 fe59a05ba880dc4ad0d50e7401b1648d）。
**负例/边界**（全部 gcc 侧见缺口，clang 23.1.7 按标准）： 
| probe | gcc cc | clang cc | ftlc cc | 说明 |
|---|---|---|---|---|
| neg_emoji.cpp `int \U0001F550 = 0;` | 0 | 1 | 0 | clang `expected unqualified-id`；gcc 接受 emoji（gcc 未做 UAX31 校验）；ftlc 接受（同 gcc） |
| neg_unassigned.cpp `int \u0378 = 0;` | 0 | 1 | 0 | U+0378 未分配；clang 拒，gcc/ftlc 收 |
| neg_zwj.cpp `int a\u200d = 0;` | 0 | 0 | 0 | ZWJ（U+200D）：clang/gcc 也接受（clang 对 ZWJ 未报错） |
| neg_zwnj.cpp `int b\u200c = 0;` | 0 | 0 | 0 | 同上 |
另外探针（沙盒内）：combining-start（`int \u0301x;`）三方均拒；`int \U0001F600x;` clang 拒 gcc/ftlc 收；UTF-8 直接写的 emoji 同样 clang 拒 gcc/ftlc 收。
结论：ftlc 对 XID 合法字符（正例）与非法字符（combining-start、emoji-at-start 等）行为与 gcc 一致；clang 严格执行 UAX31 拒 emoji/未分配字符。gcc 未拒是 gcc 已知缺口，不构成 gcc=clang 的 DIFF 条件（gcc≠clang）。**判定：支持**（ftlc 能与 gcc 一致运行正例；负例与 gcc 同）。
