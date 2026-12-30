# 20-intcmp — cmp_equal / cmp_less / cmp_less_than (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：cmp_equal / cmp_less / cmp_less_than · **paper**：P0586R2 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/intcmp`
- **为什么引入**：安全整数比较：负数 vs 无符号按数学值比较，避免隐式转换把 -1 变成最大无符号。
- **用例** (`case.cpp`)：cmp_equal(-1, 0xFFFF..ull)/cmp_equal(-2,2u)/cmp_equal(3u,3)、cmp_less(-1,0u) 等、cmp_not_equal、cmp_greater、INT_MAX vs UINT_MAX、LLONG_MIN vs 0ull、constexpr static_assert；neg_double_and_bool.cpp（cmp_equal(1.5, 1)）与 repro_min.cpp。
- **实测**：case.cpp 三方 cc=0 run=0 md5 0c9c5f7089daa6d216510a664b31ee6a 一致（`eq=001|lt=111|neq=1|gt=10|ext=111|`）。neg_double_and_bool.cpp 与 repro_min.cpp：gcc/clang cc=1（bits/intcmp.h static_assert），ftlc cc=0 → DIFF = known #1121。
- **注**：清单标题里的 cmp_less_than/cmp_greater_than 不在 ISO C++20 [utility.intcmp]（该页只有 cmp_equal/not_equal/less/greater/less_equal/greater_equal/in_range；三方编译器也都无 cmp_less_than，故按标准不测这两个名字，仅测标准 6 个函数）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
