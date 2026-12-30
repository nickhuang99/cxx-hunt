# p0220r1-searchers — 支持

**判定：支持**

- **规范**：P0220R1；cppreference utility/functional/boyer_moore_searcher.html、boyer_moore_horspool_searcher.html、default_searcher.html；ISO [func.search]。
- **为什么引入**：std::search 只能朴素逐字符比较；P0220R1 引入 Searcher 抽象与 Boyer-Moore / Horspool 实现，让 search 可换策略（O(n) 预处理换取更少比较）。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_boyer_moore_searcher：gcc=clang=201603L，ftlc 未定义（实测 -dM 无此宏）→ 属已知 #701（宏缺失但功能可用：case 编译运行三方一致）
- **判定：支持**。
