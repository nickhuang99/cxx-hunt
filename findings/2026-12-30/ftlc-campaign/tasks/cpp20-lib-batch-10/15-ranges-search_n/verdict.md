# 15-ranges-search_n — std::ranges::search_n (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::search_n`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/search_n`
- **为什么引入**：连续 n 个值搜索，带投影/谓词/哨兵。
- **用例** (`case.cpp`)：3 个连续 2（位置 1 len 3）；未找到；`count==0` 返回 `{first,first}`；投影 `&S::k`；自定义谓词 `greater<>`；迭代器/哨兵重载；空 range：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `ac407136bab97f5b285e3778df5018e7` 三方一致：`found=1 len=3|none=1|zero=11|proj=1|pred=1|is=1|empty=1|`
- **探针（一致，非 DIFF）** `neg_zero_and_neg.cpp`（count==distance、count=-1）三方 cc=0 run=0 同输出 `1|0 0|`。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
