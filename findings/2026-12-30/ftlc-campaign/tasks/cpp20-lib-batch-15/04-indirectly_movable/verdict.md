# 04-indirectly_movable — std::indirectly_movable

**判定：支持**

- **feature**：std::indirectly_movable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_movable
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_movable.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：indirectly_readable 与 indirectly_writable 之间的关系：Out 能直接写入 iter_rvalue_reference_t<In>（直接移动）。
- **用例**：`case.cpp` — positive: int*->int*; negative: int*->const int*; ByVal（prvalue *）->int* = 1
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 3fce98c5bb6b5829508ffc5f47af3bae，输出 `pi=1 pc=0 byval=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
