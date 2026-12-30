# 01-numeric-simd — Data-parallel types (SIMD) (since C++26) — 拒绝

**Feature**: Data-parallel types (SIMD) (since C++26)  
**cppreference page**: `numeric/simd` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/simd.html`)  
**paper**: C++26 (P1928R15)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `numeric/simd — <simd> (C++26, P1928 Data-parallel types); in -std=c++11 the header must not`
- gcc cc=1 run=n/a md5=- | clang cc=1 run=n/a md5=- | ftlc cc=1 run=n/a md5=-
- 判定：**拒绝** — case 三方一致拒(cc=1)：01-numeric-simd 在 -std=c++11 不可用
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
