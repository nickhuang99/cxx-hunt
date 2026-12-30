# 07-ranges-find — std::ranges::find / find_if / find_if_not (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::find / find_if / find_if_not`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/find`
- **为什么引入**：加投影、哨兵、dangling 保护的 `find` 族。
- **用例** (`case.cpp`)：找到/未找到、按字段投影 `&S::id`、按 string 投影 `&S::nm`、`find_if`/`find_if_not` 带投影、空 range、`subrange` 与迭代器/哨兵重载：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `fc5053851d096713f8d59a28c6c4869b` 三方一致：`find=2 nf=1|proj=b|projstr=3|if=2 ifnot=3|empty=11|sub=2 0|`
- **探针（一致，非 DIFF）** `neg_input_not_eq.cpp`（类型无 `==`，`find` 要求 indirectly_comparable）三方 cc=1 同拒；`neg_bad_proj.cpp` 三方 cc=0 run=0 同。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
