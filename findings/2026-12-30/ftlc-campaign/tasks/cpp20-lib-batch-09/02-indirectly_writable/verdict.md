# 02-indirectly_writable — std::indirectly_writable

**判定：支持**

- **feature**：std::indirectly_writable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_writable
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_writable.html；ISO [iterator.concept.writable]`
- **为什么引入**：约束算法能往 *o 里写值（含代理写入：back_insert_iterator / ostream_iterator），是 output_iterator 与 ranges::fill/copy 的基础。
- **用例**：`case.cpp` — positive: int*<-int, back_insert_iterator<-int, ostream_iterator<-int; negative: int*<-const char*, int*<-void
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr_int=1 ptr_cchar=0 ptr_void=0 backins=1 ostream_it=1|` md5 aff675e9c13755fa0804dab83352ef13；ftlc out `ptr_int=1 ptr_cchar=0 ptr_void=0 backins=1 ostream_it=1|` md5 aff675e9c13755fa0804dab83352ef13
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
