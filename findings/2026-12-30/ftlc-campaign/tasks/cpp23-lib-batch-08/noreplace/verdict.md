# noreplace — 判定: 支持

**特性**：P2467R1「noreplace」（C++23）
**为什么引入**：ios_base::openmode 新增 noreplace 位，与 fopen("wx") 一致地独占创建文件（已存在则失败）；cppreference `cpp/io/ios_base/openmode`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: 首次 `ofstream(p, out|noreplace)` 成功 → 关闭 → 第二次同参数打开失败（`bool(b)==false`）→ 删除临时文件。输出 `first=1 second=0`。

**三方**：cc 全 0、run_rc 全 0、md5 dba9d53a6b26d5a2b93492ffd15863b8 相同。FTM `__cpp_lib_ios_noreplace 202207L` 三方相同。

**判定：支持**
