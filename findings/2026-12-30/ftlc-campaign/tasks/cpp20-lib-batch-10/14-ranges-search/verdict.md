# 14-ranges-search — std::ranges::search (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::search`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/search`
- **为什么引入**：子序列首次出现，带投影/谓词/哨兵。
- **用例** (`case.cpp`)：首次出现位置 1、len 2；无匹配 `{last,last}`；空 needle `{first,first}`；needle 长于 haystack；双向投影；自定义谓词；结果类型非 dangling：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `2855caf1061be3de43a6d9deac0c8573` 三方一致：`first=1 len=2|none=11|empty=11|longer=1|proj=1|pred=1|`
- **探针（一致，非 DIFF）** `neg_output_iter.cpp`（back_insert_iterator 当 haystack）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
