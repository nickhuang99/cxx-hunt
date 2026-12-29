# p1401r5-narrowing-contextual-conversions — 支持

**判定：支持**

- **规范**：P1401R5（Narrowing contextual conversions to bool）；cppreference `language/static_assert.html` / `language/if.html`（since C++23 改为 "an expression contextually converted to bool where the conversion is a constant expression"）。
- **为什么引入**：C++17 的 `static_assert` / `if constexpr` 要求「contextually converted constant expression of type bool」，其中整型窄化转换到 `bool`（如常量 2 不落进 bool 范围）是非良构；C++23 放宽为任意到 bool 的语境转换常量表达式，与语言其它地方规则一致。
- **用例**：`case.cpp` 覆盖 `static_assert(2)`、`static_assert(1+1)`、模板里 `if constexpr (N)`（N=3）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_rc=0，输出相同（md5 7139ae34001f905bc249899d24827154，`ok=1`）。
- **边界**：这些写法在 clang 13 时代起就是扩展、GCC9+/clang13+ 早已实现（cppreference 表为 GCC 9 / Clang 13 partial / 14 完整）；三方 `-std=c++20` 下也接受（探针 e1401_20.cpp rc=0）。无 FTM。
- **判定：支持**（正面用法三方一致接受且输出相同）。
