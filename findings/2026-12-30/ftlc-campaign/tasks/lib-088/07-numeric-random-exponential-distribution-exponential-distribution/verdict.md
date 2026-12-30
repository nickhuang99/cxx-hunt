# 07-numeric-random-exponential-distribution-exponential-distribution — std::exponential_distribution<RealType>::exponential_distribution — DIFF

**Feature**: std::exponential_distribution<RealType>::exponential_distribution  
**cppreference page**: `numeric/random/exponential distribution/exponential distribution` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/exponential_distribution/exponential_distribution.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `numeric/random/exponential distribution/exponential distribution — ctors (lambda) / param_type (C++11 [rand.dist.uni.exponential])`
- gcc cc=0 run=0 md5=998c266c1a5e | clang cc=0 run=0 md5=998c266c1a5e | ftlc cc=1 run=n/a md5=-
- 判定：**DIFF** — ftlc cc=1 "expected ')' but found '('" on qualified template-id functional cast in direct-init; gcc/clang cc=0 -> same root as tasks/cpp11-lib-batch-07/normal-distribution (issue-draft there, not re-filed)
- 证据：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
