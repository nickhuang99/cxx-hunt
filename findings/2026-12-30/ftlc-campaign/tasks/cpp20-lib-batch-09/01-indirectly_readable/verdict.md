# 01-indirectly_readable — std::indirectly_readable

**判定：支持**

- **feature**：std::indirectly_readable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_readable
- **规范**：cppreference 本地 `cppreference local cpp/iterator/indirectly_readable.html；ISO [iterator.concept.readable]`
- **为什么引入**：把「迭代器能读出什么」抽象成一个 concept：*i 可转成 common_reference_with value_type&& 的值类型，供 ranges:: 算法约束。
- **用例**：`case.cpp` — positive: int*, vector<int>::iterator, const_iterator, list, string; negative: NotDeref (no operator*), ReadProxy (proxy by value)
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 viter=1 cviter=1 lister=1 str=1 notderef=0 proxy=1|` md5 87da2e049ca2fa027b17ba70d5e3a8c5；ftlc out `ptr=1 viter=1 cviter=1 lister=1 str=1 notderef=0 proxy=1|` md5 87da2e049ca2fa027b17ba70d5e3a8c5
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
