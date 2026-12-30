# 04-utility-functional-bad-function-call — std::bad_function_call — 支持

**Feature**: std::bad_function_call  
**cppreference page**: `utility/functional/bad function call` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/bad_function_call.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `utility/functional/bad function call — std::bad_function_call thrown by empty std::function (C++11 [func.wrap.func])`
- gcc cc=0 run=0 md5=bda60b1267bf | clang cc=0 run=0 md5=bda60b1267bf | ftlc cc=0 run=0 md5=bda60b1267bf
- 判定：**支持** — case 三方一致 md5 bda60b1267bf (cc=0 run=0 stdout 逐字节一致)
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
