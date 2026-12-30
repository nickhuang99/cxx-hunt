# p0226r1-math-special-functions — 支持

**判定：支持**

- **规范**：P0226R1；cppreference numeric/special_functions.html；ISO [sf.cmath]。
- **为什么引入**：C++17 补上 C 数学库缺的特殊函数（Bessel、beta、Riemann zeta、椭圆积分等），让科学计算不再依赖 Boost/TR1 扩展。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_math_special_functions：gcc=clang=201603L，ftlc 未定义 → 属已知 #701（功能已实现：case 三方输出一致）
- **判定：支持**。
