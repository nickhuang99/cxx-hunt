# 04-incrementable — std::incrementable

**判定：支持**

- **feature**：std::incrementable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/incrementable
- **规范**：cppreference 本地 `cppreference cpp/iterator/incrementable.html；ISO [iterator.concept.winc]`
- **为什么引入**：在 weakly_incrementable 上加入 regular（equality_comparable）：可多次遍历的迭代器（forward 及以上）的最小要求。
- **用例**：`case.cpp` — positive: int*, WithEq, vector::iterator; negative: NoEq (not equality_comparable)
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 witheq=1 noeq=0 viter=1|` md5 f641d1db0cd1dd6c044de65bbc3f97ca；ftlc out `ptr=1 witheq=1 noeq=0 viter=1|` md5 f641d1db0cd1dd6c044de65bbc3f97ca
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
