# 04-basic-filebuf-swap — std::basic_filebuf::swap — 支持

**Feature**: std::basic_filebuf::swap  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap.html`  
**Standard**: N3337 §27.9.1.3 [filebuf.members]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 新增 basic_filebuf::swap 成员：交换两个 filebuf 的文件句柄与缓冲状态，O(1) 且不抛异常。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 打开 filebuf a（读），swap 后 a 关闭、b 持有打开的文件并从 b 读到 "hello"，关闭 b 后两者均未打开。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 3e31d6f98c55）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
