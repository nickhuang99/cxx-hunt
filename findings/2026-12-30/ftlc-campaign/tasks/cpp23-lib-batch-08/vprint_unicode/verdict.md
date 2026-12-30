# vprint_unicode — 判定: DIFF

**特性**：P2093R14「vprint_unicode」（C++23）
**为什么引入**：std::vprint_unicode / vprint_unicode_buffered 把已类型擦除的 format_args 按 fmt 格式化并写到 FILE*（前者仅在终端走原生 Unicode API）；cppreference `cpp/io/vprint_unicode`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `vprint_unicode(stdout, ...)` [repro 1] + `vprint_unicode_buffered(stdout, ...)` [2] + `vprint_unicode_buffered(string_view, args)` [3]。

**三方**：gcc 16.2.0 与 clang 23.1.7 cc=0、run_rc=0、输出 `u 7 2.5|ub 7|ub2 s|`（md5 32eea3ef9dd7d5d919ee68802bd3ae87，两方逐字节相同）；**ftlc cc=1**：`error: use of undeclared identifier 'vprint_unicode_buffered'`（非 buffered 的 `vprint_unicode` 本体正常，单独跑 3-way 输出 `u 7 2.5` 与 gcc 相同，见 repro_min.cpp 之前的探针记录）。

**判定：DIFF — ftlc 缺 `vprint_unicode_buffered` 两个重载**（`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/format.hpp:983-986` 只声明了非 buffered 形式）。
**查重**：GitHub `repo:rysana-os/ftlc vprint_unicode_buffered` total_count 0；`vprint_nonunicode_buffered` 0；`vprint` 仅 #788（写失败静默，不同缺陷）。→ 新 issue，见 issue-draft.md。

**判定：DIFF**
