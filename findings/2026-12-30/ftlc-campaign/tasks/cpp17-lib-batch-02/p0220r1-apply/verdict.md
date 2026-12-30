# p0220r1-apply — 支持

**判定：支持**

- **规范**：P0220R1；cppreference utility/apply.html；ISO [tuple.apply]。
- **为什么引入**：C++17 前把 tuple 展开成函数实参要手写 index_sequence 辅助；P0220R1 把 apply 纳入标准，支持 tuple-like（pair/array）与成员指针。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_apply=201603L 三方相同
- **判定：支持**。
