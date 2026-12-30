# 01-iostream-category — std::iostream_category — 支持

**Feature**: std::iostream_category  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/iostream_category.html`  
**Standard**: N3337 §27.5.6 [iostream.category]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 给 <ios> 的 I/O 错误引入独立的 error_category（"iostream"）与 io_errc::stream，使 ios_base::failure 携带 std::error_code 而非裸字符串，统一到 <system_error> 体系。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/iostream_category.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 覆盖 iostream_category() 名称/同一对象/!=generic_category、make_error_code(io_errc::stream) 的 value 与 category、ifstream 打开失败异常里 code() 的 value/category/与 io_errc::stream 相等。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 ca10f741a12c）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
