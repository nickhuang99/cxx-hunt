# 17-named-comparison-is_eq-lt-lteq — is_eq / is_lt / is_lteq (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：is_eq / is_lt / is_lteq · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/named_comparison_functions`
- **为什么引入**：把三路比较结果按「==0 / <0 / <=0」命名成谓词，避免 0 字面量歧义。
- **用例** (`case.cpp`)：strong/weak/partial 各态下 is_eq/is_lt/is_lteq（unordered 全 false）、直接对 (a<=>b) 表达式使用；neg_non_ordering.cpp（is_eq(1)）；repro_min.cpp 同。
- **实测**：case.cpp 三方 cc=0 run=0 md5 4bf54a7c7aa72440c9177f60b58a49bc 一致。neg_non_ordering.cpp 与 repro_min.cpp：gcc/clang cc=1（int 不能转 partial_ordering），ftlc cc=0（且 std::is_invocable_v<decltype(is_eq), int> ftlc=1 / gcc=0）→ DIFF。
- **注**：同 05 根因：ftlc 的 is_*(partial_ordering) 通过 int->partial_ordering 转换接收任意整数。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
