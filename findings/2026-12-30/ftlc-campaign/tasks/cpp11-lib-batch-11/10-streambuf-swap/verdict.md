# 10-streambuf-swap — std::basic_streambuf::swap (protected) — DIFF

**Feature**: std::basic_streambuf::swap (protected)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_streambuf/swap.html`  
**Standard**: N3337 §27.6.3.4 [streambuf.protected]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 给 basic_streambuf 增加受保护 swap：派生类可 O(1) 交换两个缓冲区的 get/put 区域与 locale。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_streambuf/swap.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 在派生类 Buf 内 expose_swap 调 swap（合法路径），三方一致（md5 8e332ed55db0）；neg1.cpp/repro_min.cpp 在类外调 std::streambuf::swap：gcc/clang 拒绝，ftlc 接受。

## 判定
**Verdict: DIFF** — 正例三方一致；neg1/repro_min 的受保护 swap 在类外调用 gcc=clang cc=1（'swap' is protected），ftlc cc=0 run=0。根因同 09：ftlc 对内嵌库类（!user_class）跳过访问检查。dedup 见 09 的 dedup-search.txt（issue 合并写于 09/issue-draft.md）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
