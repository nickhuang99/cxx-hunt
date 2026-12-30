# 17-ranges-copy_n — std::ranges::copy_n / copy_n_result {in, out} (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::copy_n`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/copy_n`
- **为什么引入**：拷贝前 n 个元素，返回 `copy_n_result{in,out}`。
- **用例** (`case.cpp`)：n=3；n=0 返回 `{first,result}`；n=distance；`back_inserter`；返回类型 static_assert：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `0c8c9b37299c3eb0b35a39865f2a1f8e` 三方一致：`n3=3 3 :12300|n0=11 d0=9|n5=1 5|bi=2|types=1|`
- **探针（一致，非 DIFF）** `neg_negative_n.cpp`（n=-1）三方 cc=0 run=0 同输出 `0 0|`。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
