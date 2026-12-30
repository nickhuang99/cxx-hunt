# 02-io-errc — std::io_errc — 支持

**Feature**: std::io_errc  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/io_errc.html`  
**Standard**: N3337 §27.5.6.4 [ios.errc]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 的 scoped enum io_errc 只有 stream=1 一个值，配合 is_error_code_enum 特化让 enum 可隐式转为 std::error_code —— 与 std::errc 平行的一套 I/O 错误码。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/io_errc.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 static_assert 验证 scoped（不可转 int）、is_error_code_enum<io_errc> 为真、类作用域枚举值=1、implicit 转换与 make_error_code/make_error_condition 的 category 一致性。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 7427560df9ad）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
