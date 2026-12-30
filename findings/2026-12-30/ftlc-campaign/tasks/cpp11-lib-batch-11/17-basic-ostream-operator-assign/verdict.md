# 17-basic-ostream-operator-assign — std::basic_ostream::operator=(basic_ostream&&) (protected) — 支持

**Feature**: std::basic_ostream::operator=(basic_ostream&&) (protected)  
**cppreference**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/operator=.html`  
**Standard**: N3337 §27.7.3.3 [ostream.cons]  
**flags**: `-std=c++11 -O0`（三方一律）

## 为什么引入（why）
C++11 让 basic_ostream 的移动赋值成为受保护成员：派生流类（如 ostringstream）可在内部把缓冲/状态从一个流移走 —— 用户通过公有派生 ostringstream 的移动赋值使用。

## 本地文档
- cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostream/operator=.html`
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 清单 `../cpp11-lib-batch-11.features.txt`

## 用例与结果（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）
case.cpp 走 cppreference 示例：`s = std::move(std::ostringstream() << 42)` 与两份 ostringstream 对象间移动赋值，检查移动后内容。

## 判定
**Verdict: 支持** — 三方 cc=0 run=0，stdout 逐字节一致（md5 5453d85dfd38）。（注意：从类外对 std::ostream 本身做移动赋值是受保护成员访问，在 ftlc 下不报错，同根因见 19。）

详见 `case.cpp` / `cmd.txt` / `result.txt`。
