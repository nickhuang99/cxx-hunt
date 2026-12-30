# 15-put-money — std::put_money — ftlc-unsupported

**Feature**: std::put_money  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/put_money.html`  
**Standard**: N2071 进入 N3337 §27.7 [std.manip]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 的 money 操纵符 std::put_money 按 moneypunct facet 把数值格式化为货币字符串写出。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/put_money.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 ostringstream + locale::classic() 输出 put_money(12345)、put_money(12345.67)、put_money("99", true)。

## 判定
**Verdict: ftlc-unsupported（known #728）** — gcc/clang cc=0 run=0 且 stdout 一致（md5 b9f133de9812）；ftlc cc=1 且 stderr 为同一条 money facets 不支持信息 —— known #728，不重报。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
