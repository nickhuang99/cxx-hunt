# 14-contiguous_iterator — std::contiguous_iterator

**判定：支持**

- **feature**：std::contiguous_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/contiguous_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/contiguous_iterator.html；ISO [iterator.concept.contiguous]`
- **为什么引入**：保证元素在内存中连续：random_access_iterator + 派生自 contiguous_iterator_tag + to_address 语义；让 ranges 算法可用 memmove 等。
- **用例**：`case.cpp` — positive: int*, vector iter/const_iter, sameptr=1, d=2; negative: list, forward_list
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 viter=1 cviter=1 lister=0 flister=0 sameptr=1 d=2|` md5 d9c385ad9eb1162d52169a2d3b3777eb；ftlc out `ptr=1 viter=1 cviter=1 lister=0 flister=0 sameptr=1 d=2|` md5 d9c385ad9eb1162d52169a2d3b3777eb
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
