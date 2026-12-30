# 08-indirectly_swappable — std::indirectly_swappable

**判定：支持**

- **feature**：std::indirectly_swappable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_swappable
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_swappable.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：两个 indirectly_readable 类型的解引用结果可以互换：ranges::iter_swap(i1/i2) 四种组合均合法。
- **用例**：`case.cpp` — int*=1, int*/const int*=0, int*/long*=1, NoSwapIt（无可交换值）=1（三方一致，iter_swap 走 move 交换）
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 bf151c94fb21a5c0049b0ddb98200a58，输出 `pp=1 pc=0 pi_long=1 noswap=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
