# 01-ranges-overview — Constrained algorithms and algorithms on ranges (P0896R4 <algorithm>/<ranges>) — -std=c++20

**判定：支持**
- **feature**：Constrained algorithms and algorithms on ranges（`<algorithm>` + `<ranges>`，P0896R4）· **paper**：P0896R4 · **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges`
- **为什么引入**：给 `<algorithm>` 补上 concepts 约束的重载 + 投影 + 哨兵 + `dangling` 保护，使临时容器传进算法得到类型安全而非悬垂。
- **用例** (`case.cpp`)：`ranges::find` 于临时 vector 得 `std::ranges::dangling`（static_assert）；对具名 vector 得真迭代器；`ranges::sort` 带投影+比较器；`views::filter|transform` 管道进 `ranges::copy(…, back_inserter)`；空 range 的 `minmax_element` 返回 end；结构化绑定 `ranges::in_out_result{in,out}`。
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `3b3559fd4e28ea6385a5ac0d8199d8de` 三方一致：`dangling=1 idx=3|sort1=9,5,1|pipe=50,30,10,|empty=1|ret=4 4|`
- **探针**：`neg_sized_range_proj.cpp`（`views::empty<int>` 传入 `minmax_element`/`find`）三方 cc=0 run=0 同输出 `1 0|1|`。
- **FTM**：`__cpp_lib_ranges` ftlc 201911L vs gcc/clang 202110L → known #701（不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
