# 13-get-money — std::get_money — ftlc-unsupported

**Feature**: std::get_money  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/get_money.html`  
**Standard**: N2071 进入 N3337 §27.7 [std.manip]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 的 money 操纵符 std::get_money 从流里按 moneypunct facet 解析货币值（long double 或 string）。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/get_money.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 istringstream + locale::classic() 读 get_money(long double) 与 get_money(string, true)。

## 判定
**Verdict: ftlc-unsupported（known #728）** — gcc/clang cc=0 run=0 且 stdout 一致（md5 25d12ce67edf）；ftlc cc=1 且 stderr 明确写 `FTLC does not support the money facets (moneypunct, money_get, money_put, get_money, put_money)` —— 文档化不支持，且 SUMMARY.md 记为 known #728（closed completed），不重复报 issue。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
