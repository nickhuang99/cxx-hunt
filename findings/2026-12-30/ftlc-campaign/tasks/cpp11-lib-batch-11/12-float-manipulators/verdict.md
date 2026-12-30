# 12-float-manipulators — fixed / scientific / hexfloat / defaultfloat — 支持

**Feature**: fixed / scientific / hexfloat / defaultfloat  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/fixed.html`  
**Standard**: N3337 §27.5.6.4 [std.ios.manip]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 新增 std::hexfloat 操纵符（按 %a 风格输出十六进制浮点）与 std::defaultfloat 恢复默认；与已有的 fixed/scientific 一起控制 floatfield。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/fixed.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 用 ostringstream 分别测 fixed+setprecision、scientific、hexfloat、hexfloat→defaultfloat 切换、setf(fixed|scientific) 的 hexfloat 语义，并打印 fmtflags 常量值。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 7dc997bc561c）。

详见 `case.cpp` / `cmd.txt` / `result.txt`。
