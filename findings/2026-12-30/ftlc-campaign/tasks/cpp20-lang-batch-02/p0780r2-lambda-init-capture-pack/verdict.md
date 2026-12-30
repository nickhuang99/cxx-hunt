# p0780r2-lambda-init-capture-pack — 判定: 支持

**feature**: Pack-expansions in lambda init-captures (FTM)*
**paper**: P0780R2

**特性**：P0780R2「Pack-expansions in lambda init-captures」（C++20；FTM `__cpp_init_captures` 201803L）。**为什么引入**：C++14 init-capture 无法展开参数包；C++20 允许 `[...xs = ts]` / `[&...xs = ts]`（cppreference `language/lambda.html` capture 语法 case 9/10）。

**case.cpp**：按值展开求和、按引用展开求和、move-only 展开计数、泛型 lambda 内嵌展开 — 三方 cc=0 run=0，输出 `6 6 3 24`（md5 1edd595409d62f419934545fcfb63989）一致。

**FTM 备注**：ftlc `__cpp_init_captures 201304L` vs gcc/clang `201803L` —— 已知 #701（宏值旧），功能正常，不重报。

**判定：支持**（功能三方一致；FTM 值差异属已知 #701）。
