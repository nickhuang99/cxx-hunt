# 04-ranges-for_each — std::ranges::for_each / for_each_result {in, fun} (P0896R4) — -std=c++20

**判定：DIFF**
- **feature**：`std::ranges::for_each` / `for_each_result{in,fun}`（P0896R4）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/ranges/for_each`
- **为什么引入**：为 `for_each` 加投影、返回结果携带函数对象（可查调用次数/保状态）。
- **正例** (`case.cpp`)：累加求和、`in==end`、投影 `&Pt::n` 且 `r.fun(5)` 可再调用、引用修改元素平方、迭代器/哨兵重载、空 range、`views::iota`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `0a6e54a445177a3de91ce098088e72b4` 三方一致：`sum=6 in_end=1|proj_ret=10 sz=1|sq=1,4,9,16,|is=4 end=1|empty=0 1|iota=55|`
- **探针（一致，非 DIFF）** `neg_nonrange.cpp`（`for_each(42, f)`）、`neg_bad_proj.cpp`（投影产出 `std::string` 遇 `lambda(int)`）三方 cc=1 同拒。
- **DIFF（已知 #1097）** `probe_moveonly_fun.cpp`：`std::ranges::for_each`/`for_each_n` 对 move-only 可调用对象（`F(F&&)` 无拷贝）——[alg.foreach] 要求 `indirectly_unary_invocable`（内含 copy_constructible），gcc/clang 的 `requires` 为 false（输出 `0 0`），**ftlc 输出 `1 1` 并 cc=0**（ftlc 的 `__ranges_for_each` 只约束 input_range，缺可调用约束）。**known #1097（open，C++23 同一缺陷），不新开 issue**。
- **FTM**：`__cpp_lib_ranges` 见 01 条（known #701）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
