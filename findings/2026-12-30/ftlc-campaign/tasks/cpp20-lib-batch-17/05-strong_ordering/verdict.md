# 05-strong_ordering — strong_ordering (P0768R1 / C++20) — `-std=c++20 -O0`

**判定：DIFF**
- **feature**：strong_ordering · **paper**：P0768R1 · **cxx std**：C++20 · **page**：cppreference `cpp/utility/compare/strong_ordering`
- **为什么引入**：强全序的类别类型：equal 即 substitutable；提供与字面量 0 的比较并隐式降级到 weak/partial。
- **用例** (`case.cpp`)：四常量（equal==equivalent）、与 0 的 <0/==0/>0、strong->weak/partial 合法、反向不合法（static_assert !convertible_to）、1<=>2 类型 static_assert、is_gt/is_lt 等命名函数；neg_weak_to_strong.cpp 与 repro_min.cpp。
- **实测**：case.cpp 三方 cc=0 run=0 md5 f793e9944f941853a6c61324464e695b 一致。neg_weak_to_strong.cpp: gcc/clang cc=1，ftlc cc=0；repro_min.cpp（ordering->int、ordering->bool、int->ordering）同样 gcc/clang cc=1 ftlc cc=0 → DIFF。
- **注**：根因：ftlc 的强/弱/偏序在 parser_impl.h:5149 被映射成类似整数的内部排序类型（可双向 int/bool 转换；`std::strong_ordering s = 5;` 与 `bool b = s;` 均通过）。weak->strong 与 partial->weak(#1295)/partial->strong(07) 属同族。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
- **DIFF 证据**：本目录 `repro_min.cpp`（最小复现）+ `dedup-search.txt`（查重记录）+ `issue-draft.md`（草案）
