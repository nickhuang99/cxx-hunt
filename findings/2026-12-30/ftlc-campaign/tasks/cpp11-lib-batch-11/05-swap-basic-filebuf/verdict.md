# 05-swap-basic-filebuf — swap(std::basic_filebuf&, std::basic_filebuf&) 非成员 — 支持

**Feature**: swap(std::basic_filebuf&, std::basic_filebuf&) 非成员  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap2.html`  
**Standard**: N3337 §27.9.1 [fstreams] swap2  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 提供非成员 ADL swap(std::basic_filebuf&, std::basic_filebuf&)，让 `using std::swap; swap(a,b)` 与 std::swap 走 O(1) 交换而非移动。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_filebuf/swap2.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 `using std::swap; swap(a,b)`（ADL）交换两个各打开不同文件的 filebuf 并读取内容，再用 std::swap 交换一次。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 ea0c21a876ce）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
