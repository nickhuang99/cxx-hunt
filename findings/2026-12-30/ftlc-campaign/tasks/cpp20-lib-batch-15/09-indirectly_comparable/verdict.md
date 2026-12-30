# 09-indirectly_comparable — std::indirectly_comparable

**判定：支持**

- **feature**：std::indirectly_comparable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_comparable
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_comparable.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：跨两个范围的比较要求：把 Comp 作用在 projected<I1,Proj1> / projected<I2,Proj2> 上满足 indirect_binary_predicate。
- **用例**：`case.cpp` — int*: less=1; S*+成员投影=1; void 比较器=0; ToLong 投影=1; int*/long*=1
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 04cf41baf7a79bb67b5150a7f3bf6c04，输出 `pi=1 ps_proj=1 void=0 tolong=1 ptrlong=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
