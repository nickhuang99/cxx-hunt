# 20-ranges-iter_move — std::ranges::iter_move

**判定：支持**

- **feature**：std::ranges::iter_move · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/ranges/iter_move
- **规范**：cppreference 本地 `cppreference cpp/iterator/iter_move.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：从迭代器取得右值引用（或 prvalue）的定制点对象：优先 ADL iter_move，否则 std::move(*t) / *t；被 ranges::iter_swap 与移动算法使用。
- **用例**：`case.cpp` — int*/move_iterator/ProxIt（ADL iter_move）→ int&&；MoveOnly 搬走 v=1；NoDeref（ADL iter_move 但 * 返回 Tag&）仍可调用；int 不可调用
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 44f830ddc5272e1a55a7a250a8f2023d，输出 `p=1 mv=1 prox=1 adl_no_deref=1 no_deref=0|moved=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
