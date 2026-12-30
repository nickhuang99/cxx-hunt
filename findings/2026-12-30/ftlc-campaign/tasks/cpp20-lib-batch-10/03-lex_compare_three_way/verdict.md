# 03-lex_compare_three_way — std::lexicographical_compare_three_way (P0768R1) — -std=c++20

**判定：DIFF**
- **feature**：`std::lexicographical_compare_three_way`（P0768R1，C++20 `<compare>` `<algorithm>`）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/lexicographical_compare_three_way`
- **为什么引入**：三者比较返回比较类别（strong/weak/partial_ordering），用于 `< > <=>` 与 `<=>` 重载。
- **正例** (`case.cpp`)：`vector<int>` 三段比较（strong_ordering）、等长/短、空 range、自定义 `weak_ordering` 比较器（大小写不敏感）、自定义 `partial_ordering` 比较器、`vector<char>` 比较：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `113893d6de31cf7849271bea03054522` 三方一致：`lt=1 eq=1 gt=1|e=11|weak_cmp=0|partial_eq=1|chars=1|`
- **探针（非 DIFF）** `probe_weak_unequal.cpp`：自定义 `weak_ordering` 比较器 + 不等长输入 → 三方 cc=0 run=0 同输出 `weak_lt=1|`。
- **DIFF** `neg_bool_cmp.cpp`：比较器返回 `bool`（`x<y`）——[alg.three.way]/2 Mandates：`decltype(comp(*b1,*b2))` 必须是比较类别类型；gcc/clang cc=1（`static assertion failed`，libstdc++ `stl_algobase.h:1881`），**ftlc cc=0** 并正常运行（run=0）。ftlc 实现 `src/rt/prelude/algorithm.hpp:760` 只有 `using R = decltype(comp(*b1,*b2))`，无 Mandates static_assert。**新 issue 候选**。
- **查重**：`dedup-search.txt`（GitHub search `lexicographical_compare_three_way` total 0；本地快照 0 命中）。
- **复现**：`repro_min.cpp`。
- **FTM**：`__cpp_lib_three_way_comparison` 201907L 三方一致。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
