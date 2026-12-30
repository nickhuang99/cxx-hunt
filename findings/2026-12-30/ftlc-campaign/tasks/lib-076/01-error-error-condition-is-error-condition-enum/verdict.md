# 01-error-error-condition-is-error-condition-enum — std::is_error_condition_enum — DIFF

**Feature**: std::is_error_condition_enum  
**cppreference page**: `error/error condition/is error condition enum` (`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error_condition/is_error_condition_enum.html`)  
**paper**: N3337 (C++11)  
**flags**: `-std=c++11 -O0`（三方一律）

## 用例与结果
- case.cpp: `error/error condition/is error condition enum — std::is_error_condition_enum (C++11 [syserr.errcat])`
- gcc cc=0 run=0 md5=a0c5a315462a | clang cc=0 run=0 md5=a0c5a315462a | ftlc cc=1 run=n/a md5=-
- 判定：**DIFF** — ftlc cc=1 "no matching function for call to make_error_condition(MyCond)" (ADL overload in enum's namespace not found); gcc/clang cc=0 -> DIFF (new candidate)
- 证据：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（同目录）
- 环境：ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers: -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 (+x86_64-pc-linux-gnu, backward) -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm) / -std=c++11 -O0 三方一律；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。
