# p2520r0-move-iterator-concept — 判定: 支持

**特性**：P2520R0「std::move_iterator should not always be input_iterator」（C++23）
**为什么引入**：move_iterator 原先 `iterator_concept` 一律按 input_iterator；P2520R0 改为条件化（跟底层迭代器能力：RA 底层则 RA tag，否则逐级降级），使其可参与 RA 算法；同时 `iterator_category` 不再总是存在。cppreference `iterator/move_iterator.html`，[move.iterator]，feature_test `__cpp_lib_move_iterator_concept 202207L`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`move_iterator<vector<int>::iterator>::iterator_concept == random_access_iterator_tag`；`move_iterator<InIt(input-only)>::iterator_concept == input_iterator_tag`；`std::random_access_iterator<RA>` 为真；运行输出 `1`；三方 cc=0、run_rc=0、输出 md5 b026324c6904b2a9cb4b88d6d61c81d1。

**边界 boundary_traits.cpp / boundary_traits_eval.cpp**：`std::iterator_traits<MI>::iterator_concept` —— [iterator.traits] 只对指针特化提供该成员，move_iterator 的 traits 不提供；gcc/clang 拒绝。ftlc 在 static_assert 语境下被静默接受（boundary_traits.cpp ftlc rc=0），**是已知 #410*（`Some errors in a static_assert condition are ignored, so a false static_assert can pass`, open）**；把同一表达式放进 main 求值（boundary_traits_eval.cpp）ftlc 正确报错 rc=1。FTM 探针：ftlc **未定义** `__cpp_lib_move_iterator_concept`（gcc/clang=202207L）→ 已知 #701。
**判定：支持**（核心语义三方一致；两处已知 issue 命中 #410 / #701，不新开）。
