# 13-random_access_iterator — std::random_access_iterator

**判定：支持**

- **feature**：std::random_access_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/random_access_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/random_access_iterator.html；ISO [iterator.concept.random.access]`
- **为什么引入**：随机访问：+ - ++ -- += -= [] 以及全序与 sized_sentinel_for，派生自 random_access_iterator_tag。
- **用例**：`case.cpp` — positive: int*, vector iter; negative: list iter, forward_list iter; runtime: *(it+2)=30, (it+2)-it=2
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr=1 viter=1 lister=0 flister=0 lt=1 ge=1 v=30 d=2|` md5 6498824eff17790b67b057c6d47b0737；ftlc out `ptr=1 viter=1 lister=0 flister=0 lt=1 ge=1 v=30 d=2|` md5 6498824eff17790b67b057c6d47b0737
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
