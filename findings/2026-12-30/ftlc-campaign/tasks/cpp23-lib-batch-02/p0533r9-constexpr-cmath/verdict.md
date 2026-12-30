# p0533r9-constexpr-cmath — constexpr for <cmath> and <cstdlib> (P0533R9)

**判定：支持**

- **规范**：cppreference `numeric/math.html`；P0533R9。
- **为什么引入**：让 std::sqrt/std::pow/std::abs 等可在常量表达式使用（constexpr 数学函数），方便 constexpr 算法。
- **正例**：case.cpp：constexpr 变量 std::sqrt/pow/floor/ceil/fmax 与 constexpr std::abs，static_assert(std::abs(-5)==5)，运行输出；**gcc 16.2 cc=0、ftlc 0.5.5 cc=0，run_rc=0、md5 d5eef04b6cf8732503d26ddad7162f49 一致**（'sq=3 pw=1024 fd=2 cd=3 mx=2 ci=42 x=5 y=8'）。
- **边界/负例**：clang 23.1.7 cc=1（`constexpr double sq = std::sqrt(9.0)` 不是常量表达式）→ 已用 clang_constexpr_probe.cpp 单独取证：clang 23.1.7 连 `__builtin_sqrt(9.0)` 也不做常量折叠（error: constexpr variable 'a' must be initialized by a constant expression），换 /usr/include/c++/11 旧头同样拒 → 这是 **clang 23.1.7 自身限制**，不是 ftlc 的差异（DIFF 定义为 gcc=clang 但 ftlc 异；此处 gcc=ftlc）。
- **FTM**：`__cpp_lib_constexpr_cmath`：三方皆未定义（libstdc++ 亦未定义此宏）。
- **结论**：支持 — gcc=ftlc 接受并同输出；clang 23.1.7 自身不折叠 __builtin_sqrt 常量求值（probe 取证）。
