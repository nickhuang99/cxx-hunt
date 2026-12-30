# 04-numeric-math-cbrt — std::cbrt, std::cbrtf, std::cbrtl — 支持

**Feature**: std::cbrt, std::cbrtf, std::cbrtl  
**cppreference page**: `numeric/math/cbrt` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/cbrt.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `DUPLICATE of lib-078/20-numeric-math-cbrt (same page 'numeric/math/cbrt', re-run in this batch)`
- gcc cc=0 run=0 md5=8af7fc0c46a9 | clang cc=0 run=0 md5=8af7fc0c46a9 | ftlc cc=0 run=0 md5=8af7fc0c46a9
- 判定：**支持** — dup of lib-078/20-numeric-math-cbrt (same page); case 三方一致 md5 8af7fc0c46a9 (cc=0 run=0 stdout 逐字节一致)
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
