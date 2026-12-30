# p2467r1-fstream-noreplace — 判定: 支持

**特性**：P2467R1「Support exclusive mode for std::fstream」（C++23）
**为什么引入**：新增 `std::ios::noreplace`：以输出方式打开一个**已存在**的文件时失败而不截断，避免 `ofstream` 竞争性截断别处刚写好的文件（安全加固；`ios_base::openmode` 新增位）。cppreference `feature_test.html` `__cpp_lib_ios_noreplace 202207L P2467R1`；ISO [ios.base] / [fstream]。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：fresh 文件用 `ios::out|ios::noreplace` 打开成功(1) → 文件已存在时再 `noreplace` 打开失败(0) → 删除后 `noreplace|trunc` 打开(0? 见输出 `1 0 1 0 1`)；三方 cc=0、run_rc=0、输出逐字节相同 `1 0 1 0 1`（md5 446cf4e10aa5041eefc94d32f733e39b）。

FTM 探针：ftlc `__cpp_lib_ios_noreplace 202207L` = gcc 202207L = clang 202207L。
**判定：支持**（三方 cc/run/输出一致）。
