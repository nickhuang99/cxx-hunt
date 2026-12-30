# 20-header — C++ Standard Library headers — DIFF

**Feature**: C++ Standard Library headers  
**cppreference page**: `header` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `DUPLICATE of lib-081/02-header (same page 'header', re-run in this batch)`
- gcc cc=0 run=0 md5=3f6189593bef | clang cc=0 run=0 md5=3f6189593bef | ftlc cc=0 run=0 md5=a12d9c77c00d
- 判定：**DIFF** — dup of lib-081/02-header (same page); __cplusplus: ftlc reports 202302 under -std=c++11 (gcc/clang 201103) -> DIFF (new candidate, dedup 0 hits)
- 证据：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
