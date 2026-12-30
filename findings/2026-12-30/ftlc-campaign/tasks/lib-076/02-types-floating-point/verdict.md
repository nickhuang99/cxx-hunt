# 02-types-floating-point — Fixed width floating-point types (since C++23) — DIFF

**Feature**: Fixed width floating-point types (since C++23)  
**cppreference page**: `types/floating-point` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/floating-point.html`)  
**paper**: C++23 (P1467)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `types/floating-point — fixed width floating-point types (std::float32_t etc., <stdfloat>, C++23 P1467);`
- gcc cc=1 run=n/a md5=- | clang cc=1 run=n/a md5=- | ftlc cc=0 run=0 md5=85a176959228
- 判定：**DIFF** — C++C++23 header/type usable in -std=c++11: gcc/clang cc=1, ftlc cc=0 run=0 -> version gate missing, known family #1371/#1373/#1413/#1414/#1415 (not re-filed)
- 证据：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
