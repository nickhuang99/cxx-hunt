# p2156r1-duplicate-attributes — 判定: 支持

**特性**：P2156R1「Allow duplicate attributes」（DR11）。**为什么引入**：C++11 规定标准属性在每个 attribute-list 中最多出现一次；P2156R1 取消该限制，使 `[[nodiscard]] [[nodiscard]]`、`[[deprecated("a")]] [[deprecated("b")]]`、`[[maybe_unused, maybe_unused]]` 等重复写法合法（cppreference `language/attributes.html` 的 DR 表最后一行 P2156R1：`every standard attribute was required to appear at most once in an attribute-list → not required`；本地 ISO `lex` / `dcl.attr`）。
**正例 case.cpp**（`[[nodiscard]] [[nodiscard]] int f(); [[nodiscard, nodiscard]] int k(); [[deprecated("a")]] [[deprecated("b")]] int g(); int h([[maybe_unused]] [[maybe_unused]] int x);`）：三方 cc=0，输出逐字节相同 `7 8 5 9`（md5 6a4eed9ae56325d60660c69d183db8f2）。
**边界 ext_unknown_dup.cpp**（未知属性 `[[foo]] [[foo]]`）：三方 cc=0 输出 `1 2` 相同（md5 f303b7d2f2b87f9e16df05e2bca7c409）。
**判定：支持**。
