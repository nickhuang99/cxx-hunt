# 08-input_iterator — std::input_iterator

**判定：支持**

- **feature**：std::input_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/input_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/input_iterator.html；ISO [iterator.concept.input]`
- **为什么引入**：单遍读迭代：input_or_output_iterator + indirectly_readable + 派生自 input_iterator_tag。
- **用例**：`case.cpp` — positive: int*, vector iter, InIter, istream_iterator; negative: OutOnly, back_insert_iterator
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 viter=1 initer=1 outonly=0 istream_it=1 backins=0|` md5 4b4b200b16ec0eb4be8b163cb6de56b5；ftlc out `ptr=1 viter=1 initer=1 outonly=0 istream_it=1 backins=0|` md5 4b4b200b16ec0eb4be8b163cb6de56b5
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
