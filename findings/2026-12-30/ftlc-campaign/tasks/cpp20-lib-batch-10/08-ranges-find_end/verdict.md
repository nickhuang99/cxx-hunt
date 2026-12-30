# 08-ranges-find_end — std::ranges::find_end (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::find_end`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/find_end`
- **为什么引入**：加投影/哨兵/次出现语义的 `find_end`。
- **用例** (`case.cpp`)：最后一次出现 `{1,2}` 位置 4 len 2；无匹配 `{last,last}`；空 needle 返回 `{last1,last1}`（ranges::find_end 与标准 `find_end` 不同）；needle 长于 haystack；双向投影重载；自定义谓词：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `d400f035ed8ac3abe5f7851cfb120a64` 三方一致：`last=4 len=2|none=11|empty=1|longer=1|proj=2|pred=4|`
- **探针（一致，非 DIFF）** `neg_output_as_needle.cpp`（back_insert_iterator 当 needle）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
