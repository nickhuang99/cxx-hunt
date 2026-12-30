# p2419r2-chrono-encoding-format — 判定: 支持

**特性**：P2419R2「Clarify handling of encodings in localized formatting of chrono types」（C++23, DR）
**为什么引入**：澄清 chrono 的本地化（locale）format 输出按 locale 字符集/编码处理（如 `%a %b` 在非 UTF-8 locale 下仍产出有效字符串），消除实现分歧。cppreference `chrono/format.html` / `formation` locale 段，[time.format]，feature_test `__cpp_lib_chrono`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`sys_days` 2025-03-15 用 `std::format(std::locale("C"), "{:%a %b %d}", d)` 输出 `Sat Mar 15`，无 locale 版同；三方 cc=0、run_rc=0、输出 `Sat Mar 15|Sat Mar 15` 逐字节相同（md5 c3415a671ead15816228b7574039349d）。

FTM：`__cpp_lib_chrono` ftlc=201907L = gcc=clang=201907L。
**判定：支持**。
