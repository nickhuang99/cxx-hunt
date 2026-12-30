# 17-incrementable-traits — std::incrementable_traits

**判定：支持**

- **feature**：std::incrementable_traits · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/incrementable_traits
- **规范**：cppreference 本地 `cppreference cpp/iterator/incrementable_traits.html；ISO [iterator.incrementable.traits]`
- **为什么引入**：在 iterator_traits 之外给「非标准迭代器/指针」可定制的 difference_type 计算（含 operator- 回退）。
- **用例**：`case.cpp` — ptrdiff_t for pointers; difference_type member; operator- integral fallback; empty primary for no match; const T forwards
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 cptr=1 withdiff=1 withsub=1 nonsub=0 empty_has=0 const_withdiff=1|` md5 84ff0a338515a657465c7751c5a6dbb8；ftlc out `ptr=1 cptr=1 withdiff=1 withsub=1 nonsub=0 empty_has=0 const_withdiff=1|` md5 84ff0a338515a657465c7751c5a6dbb8
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
