# p2499r0-string-view-explicit — 判定: 支持

**特性**：P2499R0「std::basic_string_view range constructor should be explicit」（C++23）
**为什么引入**：`basic_string_view(It first, It last)` 与 `basic_string_view(R&&)` 原先隐式可转换，导致 `std::string_view sv = vector<char>;` 之类意外转换/悬垂；P2499R0 把 range 构造设为 `explicit`。cppreference `string/basic_string_view/basic_string_view.html`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`string_view sv{v.begin(), v.end()}` 与 `string_view sv2{v}` 直接初始化成功，输出 `ab ab`；三方 cc=0、run_rc=0、输出 md5 182915d045a7e07e3afe3bbc35079792。

**反例 neg_copy_init.cpp**：`std::string_view sv = v;`（copy-init，应被 explicit 拒绝）→ 三方 cc=1（gcc `conversion from 'std::vector<char>' to non-scalar type`；clang `no viable conversion`；ftlc `cannot convert 'v' from 'std::vector<char>'`）。
**判定：支持**。
