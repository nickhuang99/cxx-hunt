# 11-ranges-count — std::ranges::count / count_if (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::count / count_if`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/count`
- **为什么引入**：计数加投影 + 哨兵。
- **用例** (`case.cpp`)：`count(v,2)=3` 与 absent=0；投影 `&S::k`；`count_if` 带投影；迭代器/哨兵重载；空 range；`subrange`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `980fc24365314744f5c9e153ec5e19e7` 三方一致：`count=3 absent=0|proj=2|if=1|is=3 2|empty=0 0|sub=3|`
- **探针（一致，非 DIFF）** `neg_count_void_proj.cpp`（投影返回 void）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
