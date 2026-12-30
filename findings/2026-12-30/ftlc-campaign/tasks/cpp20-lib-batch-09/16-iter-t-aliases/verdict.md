# 16-iter-t-aliases — iter_value_t / iter_difference_t / iter_reference_t / iter_const_reference_t / iter_rvalue_reference_t / iter_common_reference_t

**判定：支持**

- **feature**：iter_value_t / iter_difference_t / iter_reference_t / iter_const_reference_t / iter_rvalue_reference_t / iter_common_reference_t · **paper**：P0896R4 + P2259R1 (DR, iter_rvalue_reference_t / iter_common_reference_t) · **cxx std**：C++20 · **page**：iterator/iter_t
- **规范**：cppreference 本地 `cppreference cpp/iterator/iter_t.html；ISO [iterator.assoc.types]`
- **为什么引入**：把「迭代器的关联类型」从迭代器类抽成别名模板，供 ranges 算法与 projection 使用（C++20 引入，P2259R1 修正了 iter_rvalue_reference_t/iter_common_reference_t）。
- **用例**：`case.cpp` — is_same_v checks for the six aliases on int* and const int* const
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `val=1 diff=1 ref=1 rref=1 cref=1 cval=1|` md5 59299ba33ac5b6a36e4c94e6de15aa43；ftlc out `val=1 diff=1 ref=1 rref=1 cref=1 cval=1|` md5 59299ba33ac5b6a36e4c94e6de15aa43
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
