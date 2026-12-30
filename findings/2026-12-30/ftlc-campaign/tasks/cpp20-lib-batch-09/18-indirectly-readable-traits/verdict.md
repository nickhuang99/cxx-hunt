# 18-indirectly-readable-traits — std::indirectly_readable_traits

**判定：支持**

- **feature**：std::indirectly_readable_traits · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_readable_traits
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_readable_traits.html；ISO [iterator.traits]`
- **为什么引入**：给「可读类型」（指针、数组、带 value_type/element_type 的代理）计算 value_type；两者冲突时为空。
- **用例**：`case.cpp` — ptr/array/value_type/element_type/conflict->empty/const forward
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 cptr=1 arr=1 arr_const=1 withval=1 withelem=1 both_has=0 const_withval=1|` md5 8997d8e2cb464b88d0e0a4674c1a7372；ftlc out `ptr=1 cptr=1 arr=1 arr_const=1 withval=1 withelem=1 both_has=0 const_withval=1|` md5 8997d8e2cb464b88d0e0a4674c1a7372
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
