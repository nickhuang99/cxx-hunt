# 19-ranges-move — std::ranges::move / move_result {in, out} (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::move`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/move`
- **为什么引入**：移动语义的 range 化，带哨兵/range 重载，返回 `move_result{in,out}`。
- **用例** (`case.cpp`)：重叠左移移动；move-only `Tracked`（deleted 拷贝）；range 重载；`std::string` 移动；空 range：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `1e7c29ad67ff53c33fd1f0de2684428f` 三方一致：`ov=5 3 :34545|mo=10,20,30 src_moved=1 3|rng=987 3|str=alphabeta|empty=1|`
- **探针（一致，非 DIFF）** `neg_const_src.cpp`（不可移动赋值类型）三方 cc=1 同拒；`neg_output_const.cpp`（const 目标）三方 cc=1 同拒。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
