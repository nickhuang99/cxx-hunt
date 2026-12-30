# 09-output_iterator — std::output_iterator

**判定：支持**

- **feature**：std::output_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/output_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/output_iterator.html；ISO [iterator.concept.output]`
- **为什么引入**：约束只写迭代器与其可写值类型（indirectly_writable），配合弱递增可用于 ranges::fill/copy 输出端。
- **用例**：`case.cpp` — positive: int*<-int, back_insert_iterator<-int, ostream_iterator<-int, vector iter<-int; negative: ptr<-const char*, backins<-const char*
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr_int=1 ptr_cchar=0 backins_int=1 backins_char=0 viter_int=1 ostream_it_int=1|` md5 7a3ee9cbe0b7f11148d4320c7d25e1d1；ftlc out `ptr_int=1 ptr_cchar=0 backins_int=1 backins_char=0 viter_int=1 ostream_it_int=1|` md5 7a3ee9cbe0b7f11148d4320c7d25e1d1
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
