# 16-ranges-copy_copy_if — std::ranges::copy / ranges::copy_if (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::copy / copy_if`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/copy`
- **为什么引入**：带哨兵/投影的拷贝与条件拷贝，返回 `in_out_result`。
- **用例** (`case.cpp`)：`copy` 返回 `.in/.out`；`copy_if` 谓词；`copy_if` 带投影 `&S::k`（目标为 `vector<S>`）；`back_inserter` 输出；空 range；结果类型 static_assert：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `8e9f380679b70408edc38553ac2ac120` 三方一致：`copy=1 5 :12345|if=2 :24000|proj=2 23|bi=5|empty=1|types=1|`
- **探针（一致，非 DIFF）** `neg_const_src_move.cpp`（const 源 copy_if，输出到 vector→非 const 目标）三方 cc=0 run=2 同。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
