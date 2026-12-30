# 13-ranges-equal — std::ranges::equal (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::equal`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/equal`
- **为什么引入**：两 range 相等判断，带投影/谓词/哨兵/长度提前检查。
- **用例** (`case.cpp`)：相等/不等/长度不同；投影 `&S::k`；谓词；大小写不敏感字符串；4 迭代器与带谓词形式；空 vs 空、空 vs 非空；view 与容器比较：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `70cd8977849bb80b7a71838bb25c1e27` 三方一致：`eq=1 ne=0 len=0|proj=1|pred=1|ci=1|is4=1 is4p=1|empty=1 0|view=1|`
- **探针（一致，非 DIFF）** `neg_non_comparable.cpp` 三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
