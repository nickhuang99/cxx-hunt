# 06-ranges-all_any_none_of — std::ranges::all_of / any_of / none_of (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::all_of / any_of / none_of`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/all_any_none_of`
- **为什么引入**：旧版 all/any/none_of 加概念约束 + 投影 + 哨兵。
- **用例** (`case.cpp`)：一般判定；空 range（all=true any=false none=true）；投影 `&S::n`；迭代器/哨兵重载；`any_of` 短路（calls=2）：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `2c85ac5a8f097ff21b3500e1694e3e80` 三方一致：`all=1 any=1 none=1|empty=101|proj=111|is=1|short=1 calls=2|`
- **探针（一致，非 DIFF）** `neg_bad_pred.cpp`（谓词不接受 int）三方 cc=1 同拒；`neg_single_pass_copy.cpp`（`istream_iterator` 单遍输入、谓词非纯）三方 cc=0 run=1 同。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
