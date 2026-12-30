# 02-numeric-random-poisson-distribution-reset — std::poisson_distribution<IntType>::reset — 支持

**Feature**: std::poisson_distribution<IntType>::reset  
**cppreference page**: `numeric/random/poisson distribution/reset` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/poisson_distribution/reset.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `numeric/random/poisson distribution/reset — reset() clears cached state, keeps parameters (C++11 [rand.dist.pois.poisson])`
- gcc cc=0 run=0 md5=2ed1f7a3fa94 | clang cc=0 run=0 md5=2ed1f7a3fa94 | ftlc cc=0 run=0 md5=2ed1f7a3fa94
- 判定：**支持** — case 三方一致 md5 2ed1f7a3fa94 (cc=0 run=0 stdout 逐字节一致)
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
