# 07-sized_sentinel_for — std::sized_sentinel_for

**判定：支持**

- **feature**：std::sized_sentinel_for · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/sized_sentinel_for
- **规范**：cppreference 本地 `cppreference cpp/iterator/sized_sentinel_for.html；ISO [iterator.concept.sizedsentinel]`
- **为什么引入**：sentinel 与迭代器之差可用 O(1) 求出（distance(ranges::begin(r), ranges::end(r))），ranges::sized_range 的基础。
- **用例**：`case.cpp` — positive: int*/int*, SntSub/int*; negative: SntNoSub/int* (no operator-), long/int*
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr_ptr=1 ptr_sntnosub=0 ptr_sntsub=1 long_ptr=0 dist=0|` md5 78c1179f5415b967fde95bacfc8bad77；ftlc out `ptr_ptr=1 ptr_sntnosub=0 ptr_sntsub=1 long_ptr=0 dist=0|` md5 78c1179f5415b967fde95bacfc8bad77
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
