# 06-string-basic-string-rend — std::basic_string<CharT,Traits,Allocator>::rend, std::basic_string<CharT,Traits,Allocator>::crend — 支持

**Feature**: std::basic_string<CharT,Traits,Allocator>::rend, std::basic_string<CharT,Traits,Allocator>::crend  
**cppreference page**: `string/basic string/rend` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/rend.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `DUPLICATE of lib-076/18-string-basic-string-rend (same page 'string/basic string/rend', re-run in this batch)`
- gcc cc=0 run=0 md5=15da9abc8e63 | clang cc=0 run=0 md5=15da9abc8e63 | ftlc cc=0 run=0 md5=15da9abc8e63
- 判定：**支持** — dup of lib-076/18-string-basic-string-rend (same page); case 三方一致 md5 15da9abc8e63 (cc=0 run=0 stdout 逐字节一致)
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
