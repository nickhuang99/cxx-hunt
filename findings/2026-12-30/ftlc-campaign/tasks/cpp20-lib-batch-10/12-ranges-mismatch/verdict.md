# 12-ranges-mismatch — std::ranges::mismatch / mismatch_result {in1, in2} (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::mismatch / mismatch_result{in1,in2}`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/mismatch`
- **为什么引入**：第一个不等对，带投影/哨兵。
- **用例** (`case.cpp`)：位置 2 不等；相同得 end/end；不等长在短端止；双向投影；大小写不敏感谓词；迭代器/哨兵重载（4 迭代器与带谓词形式）；空 range：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `35a8dc1a99b942d40e10f945171de37b` 三方一致：`m=2 2|same=11|len=2 1|proj=1 1|ci=2|is=2 2|empty=1 1|`
- **探针（一致，非 DIFF）** `neg_output_as_first.cpp` 三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
