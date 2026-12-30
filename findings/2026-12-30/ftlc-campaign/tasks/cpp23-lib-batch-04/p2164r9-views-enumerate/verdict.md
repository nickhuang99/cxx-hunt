# p2164r9-views-enumerate — 判定: 支持

**特性**：P2164R9「views::enumerate」（C++23）
**为什么引入**：新增 `std::views::enumerate`：把 range 的每个元素投影成 `(index, value)` 的 tuple-like（不是 pair，避免结构化绑定拷贝），便于带下标的遍历。cppreference `ranges/enumerate_view.html`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`vector<char>{'a','b'} | views::enumerate` 结构化绑定输出 `0a 1b `；三方 cc=0、run_rc=0、输出 `0a 1b |` 逐字节相同（md5 b82fd8012d780db262d42fde60c0dd57）。

FTM 探针：ftlc `__cpp_lib_ranges_enumerate 202302L` = gcc = clang。
**判定：支持**。
