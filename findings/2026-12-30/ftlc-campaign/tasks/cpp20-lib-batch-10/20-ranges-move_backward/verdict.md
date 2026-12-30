# 20-ranges-move_backward — std::ranges::move_backward (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::move_backward`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/move_backward`
- **为什么引入**：重叠向尾移动，带哨兵/range 重载，返回 `move_backward_result{in,out}`。
- **用例** (`case.cpp`)：重叠右移移动；`unique_ptr` 移动；`subrange` range 重载；空 range：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `c0c57d1fcf5bee27c9578a4334f3ce1d` 三方一致：`ov=3 2 :12123|ptr=78 null=1 0|rng=3 :00012|empty=1 5|`
- **探针（一致，非 DIFF）** `neg_forward_only.cpp`（`forward_list` 非双向）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
