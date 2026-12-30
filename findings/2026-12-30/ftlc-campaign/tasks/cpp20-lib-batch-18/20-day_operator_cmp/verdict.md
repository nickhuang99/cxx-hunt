# 20-day_operator_cmp — day::operator== / operator<=> — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::day::operator== / operator<=>`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/day/operator_cmp`；规范：ISO [time.cal.day.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/operator_cmp.html
- **为什么引入**：day 的 == 与 <=>（返回 strong_ordering），并合成 < <= > >= !=；按 unsigned 值比较（含 !ok() 值）。
- **用例**（`case.cpp`）：constexpr static_assert 全套比较（x{13}/y{31}）、chrono_literals 6d/9d、返回类型 strong_ordering/bool、!ok() 值 bad0{0} < bad40{40} 也可比较。
- **实测**：case.cpp 三方 cc=0 run=0 md5 de41ac42af7d1f19b0b7fc6a0df6c99d 一致（`ok=1,1,1,1,1,1,1,1,1,1|`）。
- **依据/备注**：负例（day 与 int 比较）三方一致 cc=1（探测记录，不入 case）；同族 batch-17 05-strong_ordering/07 的 ordering↔int 隐式转换 DIFF 与本条无关（day 本身比较无泄漏）。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
