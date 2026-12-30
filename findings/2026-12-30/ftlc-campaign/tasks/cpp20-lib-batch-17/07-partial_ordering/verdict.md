# 07-partial_ordering — partial_ordering (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：partial_ordering · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/partial_ordering`
- **为什么引入**：偏序类别类型：unordered 与所有值（含自身）不可比，对应浮点 NaN。
- **用例** (`case.cpp`)：四常量（unordered 与 0 比较全 false，!=0 为 true）、NaN <=> 1.0/1.0 <=> NaN/NaN <=> NaN 均 unordered、+/-0 等价、is_* 对 unordered 全 0；neg_unordered_in_strong.cpp 与 repro_min.cpp。
- **实测**：case.cpp 三方 cc=0 run=0 md5 f4c1100096203b0d04aadddf67b64ed6 一致。neg_unordered_in_strong.cpp 与 repro_min.cpp（partial->strong 隐式转换）：gcc/clang cc=1 ftlc cc=0 → DIFF。
- **注**：partial->strong 是 #1295 家族的兄弟对（未在 #1295 正文出现），issue-draft 建议并入 #1295 或与 05 同报。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
