# 10-compare_three_way — compare_three_way (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：compare_three_way · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/compare_three_way`
- **为什么引入**：透明函数对象，转发 x <=> y（含指针的严格全序），用于算法与泛型比较器。
- **用例** (`case.cpp`)：int/string/指针/Pt(defaulted <=>)、返回 strong/weak 类型；neg_not_bool_comparator.cpp 把 compare_three_way 传给 std::sort（应因不是 bool 比较器而拒绝）；repro_min.cpp 同。
- **实测**：case.cpp 三方 cc=0 run=0 md5 85d48318d61f97ff028f9b632b5bd399 一致。neg_not_bool_comparator.cpp 与 repro_min.cpp：gcc/clang cc=1（stl_heap.h/stl_algo.h 报 strong_ordering 不能转 bool），ftlc cc=0 且运行排序输出 213 → DIFF。
- **注**：同 05 根因（ordering->bool 隐式转换），issue-draft 合并进 05 的单一 issue。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
