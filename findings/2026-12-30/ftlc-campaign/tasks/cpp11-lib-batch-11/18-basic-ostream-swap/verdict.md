# 18-basic-ostream-swap — std::basic_ostream::swap (经 ostringstream 公有 swap) — 支持

**Feature**: std::basic_ostream::swap (经 ostringstream 公有 swap)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/swap.html`  
**Standard**: N3337 §27.7.3.5 [ostream.members]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 给 basic_ostream 增加受保护的 swap（交换除 rdbuf 外的状态），公开派生类 ostringstream::swap 暴露它，可 O(1) 交换两个输出流。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/swap.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 ostringstream::swap 与 std::swap 交换两个已有内容的 ostringstream，检查交换后 str()。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 904b03affdf4）。（类外直接调 std::ostream::swap 属受保护访问，ftlc 不拒，同根因见 20。）

详见 `case.cpp` / `cmd.txt` / `result.txt`。
