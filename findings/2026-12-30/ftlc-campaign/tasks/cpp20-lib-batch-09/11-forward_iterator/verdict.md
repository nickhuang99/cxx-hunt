# 11-forward_iterator — std::forward_iterator

**判定：支持**

- **feature**：std::forward_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/forward_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/forward_iterator.html；ISO [iterator.concept.forward]`
- **为什么引入**：多遍保证：incrementable + input_iterator + sentinel_for<I,I> + 派生自 forward_iterator_tag（要求可比较、可默认构造）。
- **用例**：`case.cpp` — positive: int*, vector/list/forward_list iter; negative: istream_iterator, back_insert_iterator
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 viter=1 lister=1 flister=1 istream_it=0 backins=0|` md5 100fba6b0b7679bbb8469c0afc3a6b95；ftlc out `ptr=1 viter=1 lister=1 flister=1 istream_it=0 backins=0|` md5 100fba6b0b7679bbb8469c0afc3a6b95
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
