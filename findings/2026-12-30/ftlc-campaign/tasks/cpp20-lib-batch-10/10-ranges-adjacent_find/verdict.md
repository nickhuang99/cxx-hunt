# 10-ranges-adjacent_find — std::ranges::adjacent_find (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::adjacent_find`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/adjacent_find`
- **为什么引入**：加投影 + 谓词 + 哨兵的相邻查找。
- **用例** (`case.cpp`)：相等对位置 1；自定义 `ranges::greater` 降序对位置 1；投影 `&S::k`；无相邻/单元素/空返回 end；迭代器/哨兵重载：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `de0fc4774b1b44caaeeb1130c8903471` 三方一致：`eq=1|pred=1|proj=1|none=1 one=1 empty=1|is=1|`
- **探针（一致，非 DIFF）** `neg_input_iter.cpp`（`istream_iterator` 为 input_iterator，`adjacent_find` 要求 forward）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
