# 14-get-time — std::get_time — 支持

**Feature**: std::get_time  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/get_time.html`  
**Standard**: N2071 进入 N3337 §27.7 [std.manip]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 新增 std::get_time：按 strftime 格式从流里解析日期时间到 std::tm。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/get_time.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 解析 "2021-04-15 10:30:45"、非日期输入应 fail=1、纯时间格式。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 cc5a933f2463）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
