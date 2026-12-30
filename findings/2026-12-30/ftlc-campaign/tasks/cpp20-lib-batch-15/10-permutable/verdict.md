# 10-permutable — std::permutable

**判定：支持**

- **feature**：std::permutable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/permutable
- **规范**：cppreference 本地 `cppreference cpp/iterator/permutable.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：forward_iterator 加上「能重排」的要求：indirectly_movable_storable<I,I> && indirectly_swappable<I,I>。
- **用例**：`case.cpp` — int*/list/flist=1; const int*=0; vector<MoveOnly>=1
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 4f662438d1003125349fc361ff1032a2，输出 `pi=1 plist=1 pflist=1 pc=0 vm=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
