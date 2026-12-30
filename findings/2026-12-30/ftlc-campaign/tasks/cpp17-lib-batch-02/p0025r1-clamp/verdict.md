# p0025r1-clamp — 支持

**判定：支持**

- **规范**：P0025R1；cppreference algorithm/clamp.html；ISO [alg.clamp]。
- **为什么引入**：手写 min(max(v, lo), hi) 易写反参数且多求值；P0025R1 提供 constexpr clamp（返回实参引用，可带比较器）。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_clamp=201603L 三方相同
- **判定：支持**。
