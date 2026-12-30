# 03-weakly_incrementable — std::weakly_incrementable

**判定：支持**

- **feature**：std::weakly_incrementable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/weakly_incrementable
- **规范**：cppreference 本地 `cppreference cpp/iterator/weakly_incrementable.html；ISO [iterator.concept.winc]`
- **为什么引入**：只有 ++（前置/后置）和 difference_type 的最小可递增要求，是 input_or_output_iterator 的底座。
- **用例**：`case.cpp` — positive: int*, Inc, BadDiff=0 (unsigned is not signed-integer-like), NoInc=0, bool=0
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 inc=1 baddiff=0 noinc=0 bool=0|` md5 332abdccdbc496ff40d25f0081f30d7f；ftlc out `ptr=1 inc=1 baddiff=0 noinc=0 bool=0|` md5 332abdccdbc496ff40d25f0081f30d7f
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
