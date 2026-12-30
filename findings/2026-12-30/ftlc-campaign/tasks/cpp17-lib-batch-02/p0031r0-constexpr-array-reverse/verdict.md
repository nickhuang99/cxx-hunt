# p0031r0-constexpr-array-reverse — 支持

**判定：支持**

- **规范**：P0031R0；cppreference iterator/reverse_iterator.html、containers/array.html；ISO [array.syn]、[reverse.iterators]、[iterator.range]。
- **为什么引入**：C++17 前 std::array 与反向/移动迭代器、begin/end/size 都不能用于常量表达式，导致 constexpr 算法受限；P0031R0 全部加 constexpr。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_array_constexpr：gcc=clang=201803L，ftlc 未定义 → 属已知 #701（case 的 static_assert 全通过）
- **判定：支持**。
