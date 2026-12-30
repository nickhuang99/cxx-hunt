# 06-sentinel_for — std::sentinel_for

**判定：DIFF**

- **feature**：std::sentinel_for · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/sentinel_for
- **规范**：cppreference 本地 `cppreference cpp/iterator/sentinel_for.html；ISO [iterator.concept.sentinel]（semiregular<S> && input_or_output_iterator<I> && weakly-equality-comparable-with<S,I>）`
- **为什么引入**：把「结束位置」与「迭代器类型」解耦：一个 sentinel 可以不是迭代器，只要与迭代器 weakly-equality-comparable 即可。
- **用例**：`case.cpp` — positive: int*/int*, Snt/int*, BadSnt/int*=0, long/int*=0; DIFF: Snt/vector<int>::iterator gcc=0 ftlc=1
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `ptr_ptr=1 ptr_long=0 ptr_snt=1 ptr_badsnt=0 viter_snt=0|` md5 03e43e2def33e037ae41237517319b3e；ftlc out `ptr_ptr=1 ptr_long=0 ptr_snt=1 ptr_badsnt=0 viter_snt=1|` md5 8b230675fe517ec31cc24a5733820c2a
- **三方同输出**：false
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 详情**：`repro_min.cpp` / `probe_neg_veciter_is_ptr.cpp` — ftlc 把 `std::vector<int>::iterator` 与 `int*` 视为同一类型（`is_same_v<VI,int*>=1`，`iterator_traits<>` 与 int* 相同），于是 `sentinel_for<Snt, vector<int>::iterator>` 在 ftlc=1，而 gcc/clang（`__gnu_cxx::__normal_iterator`）判 0。见 `issue-draft.md` / `dedup-search.txt`（查重 0 命中 → 新 issue 候选，HP 复核后再提）。
