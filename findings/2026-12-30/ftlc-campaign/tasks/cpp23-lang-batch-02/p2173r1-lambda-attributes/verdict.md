# p2173r1-lambda-attributes — 支持

**判定：支持**

- **规范**：P2173R1（Attributes on lambdas）；cppreference `language/lambda.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html`，C++23 语法：`[ captures ] front-attr (optional) ( params ) specs exception back-attr (optional) ...`）。
- **为什么引入**：C++20 前 lambda 的语法位置不允许 attribute（`[]() [[nodiscard]]` 解析不了）；P2173R1 让 lambda 可在起首（`front-attr`，位于 `[captures]` 与参数表之间）及其它指定位置带 attribute。
- **用例**：`case.cpp` 用 front-attr 位置：`[] [[nodiscard]] () { return 1; }`、`[] [[nodiscard]] (int x)`、`[] [[deprecated]] () -> int`（gcc/clang 对 deprecated 出 warning）。
- **实测**（-std=c++23 -O0）：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 均 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。
- **注意** `probe_back_attr_clang_rejects.cpp`：`[]() [[nodiscard]]` 这种把 attribute 放在**参数表之后**的写法 —— clang 23.1.7 拒绝（`'nodiscard' attribute cannot be applied to types`），而 gcc 16.2 只警告、ftlc 接受。这是 **clang 自身对其 C++20 语法位置的严格解读**（C++23 的 back-attr 位于 exception 之后、在 `->` 之前），非 ftlc 误接受——不记为 ftlc DIFF。
- **FTM**：P2173R1 无专属 `__cpp_` 宏（cppreference 行无 * 标记）。
- **判定：支持**（front-attr 主用法三方一致）。
