# p0185r1-swappable-traits — 支持

**判定：支持**

- **规范**：P0185R1；cppreference utility/swap.html、type_traits.html；ISO [meta.unary.prop]。
- **为什么引入**：C++11 的 swap 相关类型特征（has_swap 等）缺失且不考 ADL/noexcept；P0185R1 加 is_swappable / is_nothrow_swappable / is_swappable_with / is_nothrow_swappable_with。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_is_swappable=201603L 三方相同
- **判定：支持**。
