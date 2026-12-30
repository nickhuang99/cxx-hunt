# 05-ranges-for_each_n — std::ranges::for_each_n / for_each_n_result (P0896R4) — -std=c++20

**判定：支持**
- **feature**：`std::ranges::for_each_n` / `for_each_n_result{in,fun}`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/for_each_n`
- **为什么引入**：对前 n 个元素应用函数并带回新迭代器位置与函数对象。
- **用例** (`case.cpp`)：前 3 个元素乘 2、`res.in==begin+3`、投影 `&P::first`、`n=0` 不调用且返回 begin、`n==distance`、非公共哨兵 view (`iota|take`) 的 `for_each_n`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `60eec016a5fd80e265e47173faa638bb` 三方一致：`v=2,4,6,4,5,|next=3|proj=123 1|zero=0 1|all=24 1|view=46 1|`
- **探针（一致，非 DIFF）** `neg_neg_n.cpp`（n=-1）：三方 cc=0 run=0 同输出 `0 0|`（n<=0 无效果；标准为 UB/前置条件，三方表现一致）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
