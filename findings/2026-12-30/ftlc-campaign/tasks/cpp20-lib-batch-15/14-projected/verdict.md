# 14-projected — std::projected

**判定：支持**

- **feature**：std::projected · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/projected
- **规范**：cppreference 本地 `cppreference cpp/iterator/projected.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：把 indirectly_readable 的 I 与 callable 的 Proj 组合成一个新的 indirectly_readable 类型（reference 为 Proj& 作用结果），并让 incrementable_traits 传播 difference_type；间接层防 ADL 误关联。
- **用例**：`case.cpp` — P0=projected<int*,identity>、P1=projected<int*,Neg>、P2=projected<S*,int S::*> 的 value_type/iter_reference_t/difference_type 全一致；含 cppreference Holder<Incomplete>* ADL 例
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 841ab00d7aaa1f30556a6d8fc4431fa0，输出 `p0_vt=1 p0_ref=1 p0_dt=1 p1_vt=1 p1_ref=1 p1_dt=1 p2_vt=1 p2_ref=1 p2_dt=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
