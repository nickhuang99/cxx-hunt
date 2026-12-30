# vprint_nonunicode — 判定: DIFF

**特性**：P2093R14「vprint_nonunicode」（C++23）
**为什么引入**：std::vprint_nonunicode / vprint_nonunicode_buffered 是 vprint_unicode 的非 Unicode-API 分支（始终把字节原样写 FILE*）；cppreference `cpp/io/vprint_nonunicode`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `vprint_nonunicode(stdout, ...)` [1] + `vprint_nonunicode_buffered(stdout, ...)` [2] + `vprint_nonunicode_buffered(string_view, args)` [3]。

**三方**：gcc=clang cc=0、run_rc=0、输出 `n 7 2.5|nb 7|nb2 s|`（md5 73e8083f39c8c1afc06bffbdf512e0e0）; **ftlc cc=1**：`error: use of undeclared identifier 'vprint_nonunicode_buffered'`（非 buffered 的 `vprint_nonunicode` 本体正常）。

**判定：DIFF — 同 vprint_unicode，缺 buffered 重载**（同一根因，两条 feature 分别落盘）。
**查重**：`repo:rysana-os/ftlc vprint_nonunicode_buffered` total_count 0 → 新 issue（见 issue-draft.md）。

**判定：DIFF**
