# 06-weak_ordering — weak_ordering (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：weak_ordering · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/weak_ordering`
- **为什么引入**：弱全序的类别类型：equivalent 不必 substitutable（如大小写不敏感比较）；只可升级到 partial。
- **用例** (`case.cpp`)：三常量与 0 比较、weak->partial、common_comparison_category_t 规则、大小写不敏感比较函数返回 weak_ordering::equivalent/less/greater、is_* 命名函数；neg_partial_to_weak.cpp 与 repro_min.cpp。
- **实测**：case.cpp 三方 cc=0 run=0 md5 4018b8d6b9f7c10cb1efe9d5fe5cc433 一致。neg_partial_to_weak.cpp gcc/clang cc=1 ftlc cc=0 = known #1295；repro_min.cpp 的 int<->ordering/ordering->bool 与 05 同根因 → DIFF。
- **注**：partial->weak 已由 open issue #1295 覆盖（no new issue）；int/bool 转换并入 05 的 issue-draft。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
