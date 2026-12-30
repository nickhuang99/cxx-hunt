# 18-ranges-copy_backward — std::ranges::copy_backward (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::copy_backward`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/copy_backward`
- **为什么引入**：重叠向尾拷贝，带哨兵/range 重载并返回 `copy_backward_result{in,out}`。
- **用例** (`case.cpp`)：重叠右移拷贝；`subrange` range 重载；空 range 返回 `{first,result}`；结果类型 static_assert：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `7869b4bedf3d4de74343f8ab0563699d` 三方一致：`ov=3 2 :12123|rng=3 :00012|empty=1 7|types=1|`
- **探针（一致，非 DIFF）** `neg_forward_only.cpp`（`forward_list` 非双向）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
