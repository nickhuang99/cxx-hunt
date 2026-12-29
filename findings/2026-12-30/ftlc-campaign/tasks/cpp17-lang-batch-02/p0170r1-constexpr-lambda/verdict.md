# p0170r1-constexpr-lambda — 支持

**判定：支持**

- **规范**：P0170R1（constexpr lambda expressions）；cppreference `language/lambda.html` / `language/constexpr`。
- **为什么引入**：C++17 前 lambda 的 `operator()` 不能是 constexpr，闭包不能用于常量表达式；P0170R1 允许显式 `constexpr` lambda 及满足条件时隐式 constexpr。
- **用例**：`case.cpp` 覆盖显式 `[](...) constexpr`、循环体内的隐式 constexpr lambda、捕获 constexpr 局部变量的 lambda，全部在 `static_assert` 与数组界常量表达式中使用；另有运行时 mutable lambda。反例 `edge/i4_lambda_constexpr_bad.cpp`（constexpr lambda 内调用非 constexpr 函数做 static_assert）三方均 cc=1 拒绝；`edge/i3_lambda_constexpr_fn.cpp`（constexpr 函数内调用 constexpr lambda）三方输出 8 相同。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 80115b1468ae38471f95cc8a9c8adbd2，`v=36 a=24 addk=7 runtime=10 arr=4`）。
- **FTM 注记**：`ftm_probe.cpp` 输出 `__cpp_constexpr=201304`（ftlc）vs `201603`（gcc/clang）—— 行为已支持但宏值仍为 C++14 值；`__cpp_constexpr` 偏低已由上游 issue #701 覆盖。
- **判定：支持**（行为三方一致；FTM 值偏低为已知 #701 类问题）。
