# 12-bidirectional_iterator — std::bidirectional_iterator

**判定：支持**

- **feature**：std::bidirectional_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/bidirectional_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/bidirectional_iterator.html；ISO [iterator.concept.bidir]`
- **为什么引入**：可在 forward_iterator 上 -- 后退，派生自 bidirectional_iterator_tag。
- **用例**：`case.cpp` — positive: int*, vector/list iter; negative: forward_list iter
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 viter=1 lister=1 flister=0|` md5 4a8651cd44141f9302ea54f878457ac4；ftlc out `ptr=1 viter=1 lister=1 flister=0|` md5 4a8651cd44141f9302ea54f878457ac4
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
