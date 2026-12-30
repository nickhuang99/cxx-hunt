# p0005r4-not-fn — 支持

**判定：支持**

- **规范**：P0005R4 (+P0358R1)；cppreference utility/functional/not_fn.html；ISO [func.not.fn]。
- **为什么引入**：std::not1/not2 依赖 deprecated 的 unary/binary_function 且不能转发可变参数；P0005R4 引入 not_fn 完美转发包装器（可否定 lambda、成员函数指针），P0358R1 修成员指针退化。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_not_fn=201603L 三方相同。注：C++17 要求 constexpr not_fn，但 libstdc++ 11/16 用 _GLIBCXX20_CONSTEXPR 只在 C++20+ 开启，故常量表达式探针会三方一起失败——用例仅做运行期探针（非 ftlc 差异）
- **判定：支持**。
