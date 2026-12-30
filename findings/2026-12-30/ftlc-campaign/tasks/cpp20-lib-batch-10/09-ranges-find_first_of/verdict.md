# 09-ranges-find_first_of — std::ranges::find_first_of (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::find_first_of`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/find_first_of`
- **为什么引入**：为 find_first_of 加投影 + 哨兵。
- **用例** (`case.cpp`)：命中位置 0；无命中返回 last1；第二/第一 range 空返回 last1；双向投影 `&S::k`；自定义谓词 `x*2==y`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `76e7a5c5e957f53b57ee995c597e913a` 三方一致：`idx=0|none=1|empty2=1 empty1=1|proj=2|pred=5|`
- **探针（一致，非 DIFF）** `neg_non_comparable.cpp`（无比较的两个不同结构体）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
