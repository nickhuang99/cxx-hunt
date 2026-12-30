# 10-input_or_output_iterator — std::input_or_output_iterator

**判定：支持**

- **feature**：std::input_or_output_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/input_or_output_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/input_or_output_iterator.html；ISO [iterator.concept.iterator]`
- **为什么引入**：最弱迭代器概念：可递增且可解引用（*i 产生一个可引用的类型）—— range 的「强迭代器」底线。
- **用例**：`case.cpp` — positive: int*, It, vector iter, back_insert_iterator; negative: Bare, OnlyDeref
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 bare=0 onlyderef=0 incnoderef=1 it=1 viter=1 backins=1|` md5 c5000830658873919cfcb0eec65438e0；ftlc out `ptr=1 bare=0 onlyderef=0 incnoderef=1 it=1 viter=1 backins=1|` md5 c5000830658873919cfcb0eec65438e0
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
