# 18-named-comparison-is_neq-gt-gteq — is_neq / is_gt / is_gteq (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：is_neq / is_gt / is_gteq · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/named_comparison_functions`
- **为什么引入**：同 is_eq 族：!=0 / >0 / >=0 的命名谓词。
- **用例** (`case.cpp`)：strong/partial 各态下 is_neq/is_gt/is_gteq（unordered: neq=1, gt=0, gteq=0）；neg_non_ordering.cpp（is_gt(1)）；repro_min.cpp。
- **实测**：case.cpp 三方 cc=0 run=0 md5 9cb5ec303341d7ba72bd24edc50523f4 一致。neg_non_ordering.cpp 与 repro_min.cpp：gcc/clang cc=1 ftlc cc=0 → DIFF。
- **注**：同 05/17 根因。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
