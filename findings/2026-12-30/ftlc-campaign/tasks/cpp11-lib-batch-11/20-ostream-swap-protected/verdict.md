# 20-ostream-swap-protected — basic_ostream::swap (protected) — DIFF

**Feature**: basic_ostream::swap (protected)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/swap.html`  
**Standard**: N3337 §27.7.3.5 [ostream.members]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 新增的 basic_ostream::swap 是受保护成员：只应能通过派生类（如 ostringstream 的公有 swap）调用，用来交换除 rdbuf 之外的 fill/tie/locale 等状态。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/swap.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用派生类 Out 的 expose_swap 调 swap（合法路径），检查 fill/tie 交换且 rdbuf 不变（三方一致 md5 8e8c171bf3cb）。neg1.cpp/repro_min.cpp：`std::cout.swap(s);` 期望被拒。

## 判定
**Verdict: DIFF** — 正例三方一致；neg1/repro_min 的 `std::cout.swap(s)` gcc=clang cc=1（'swap' is protected），ftlc cc=0 run=0。同根因见 09（issue-draft.md 合并写于 09）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
