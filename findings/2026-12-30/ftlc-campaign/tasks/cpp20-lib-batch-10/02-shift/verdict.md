# 02-shift — std::shift_left / std::shift_right (P0769R2) — -std=c++20

**判定：DIFF**
- **feature**：`std::shift_left` / `std::shift_right`（P0769R2）· **cxx std**：C++20 · **page**：cppreference `cpp/algorithm/shift`
- **为什么引入**：给 `<algorithm>` 补一个线性「平移元素（move 赋值）」的算法，免去手写 `std::move`/回填循环。
- **正例** (`case.cpp`)：左移 3、右移 2、`n=0`（不动）、`n>=distance`（不动并返回 first/last）、空 range、裸数组 `arr`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run_rc 全 0，md5 `fc40a7fd9a0f6513d6137d87de51cbdf` 三方一致：`left=4 : 4 5 6 7 5 6 7|right=2 : 1 2 1 2 3 4 5|zero=3 0 :987|bigleft=11 bigright=11|empty=11|arr=3 :345|`
- **DIFF-1（版本门泄漏）** `probe_ranges_shift.cpp`：ftlc 在 `-std=c++20`（甚至 `-std=c++17`）接受 **C++23** 的 `std::ranges::shift_left/shift_right`（P0896R4 之后的 ranges::shift，cppreference `cpp/algorithm/ranges/shift` 标注 since C++23，`__cpp_lib_shift` 202202L）；gcc/clang 在 `-std=c++20`/`-std=c++17` cc=1（`'shift_left' is not a member of 'std::ranges'`），`-std=c++23` 才 cc=0。ftlc 实现 `src/rt/prelude/ranges.hpp:5125-5128` 无 std 版本门。同族已知 #1233（C++23 pair-from-tuple 泄漏进 C++17）。**新 issue 候选**。
- **DIFF-2（约束/前置条件未检查）** `neg_const_iter.cpp`：`const std::vector<int>` 的 `shift_left(v.begin(), v.end(), 1)` 按 [alg.shift]/1 要求元素 Cpp17MoveAssignable（`*first` 只读）→ gcc/clang cc=1（`assignment of read-only location`），**ftlc cc=0** 且生成的程序会改写 const 对象（run_rc=3 因返回值的 UB 落点；`constas2` 探针 ftlc run 打印 `233` 改写 const vector，gcc 拒）。属前置条件未拒（gcc/clang 实现为硬错）；列作证据，主 issue 以 DIFF-1 为准。
- **探针**（三方一致，非 DIFF）：`probe_neg_moveonly_elem.cpp`（`vector<unique_ptr>` shift_left，move-only 元素合法）三方 cc=0、run=2（`a[0]` 空指针 UB）；`neg_*` 其余详见 neg 输出。
- **FTM**：`__cpp_lib_shift` ftlc 202202L vs gcc/clang 201806L（C++23 的 ranges 值被 ftlc 提前报出）→ known #701，不重报。
- **查重**：`dedup-search.txt`（GitHub search `shift_left` total 0；本地 1274 issue 快照 0 命中）。
- **复现**：`repro_min.cpp`（ranges::shift_left 版本门）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -latomic) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
