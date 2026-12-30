# 20-p3068r6-constexpr-exception-types — 判定: ftlc-unsupported

**特性**：P3068R6 constexpr for exception types（C++26）
**为什么引入**：exception 类型（bad_alloc/bad_cast 等）的 what()/构造成为 constexpr，允许常量表达式 throw/catch。
**规范 / 文档**：ISO /mnt/sda3/diabloforum/cxx-2026-12-02/bad.alloc.html（constexpr what）；cppreference local en/cpp/bad_alloc.html、feature_test（`__cpp_constexpr_exceptions` 202411L）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`constexpr bool f(){ try { throw std::bad_alloc(); } catch (const std::exception&) { return true; } return false; }` + `static_assert(f())`。
- **gcc 16.2.0 cc=0 运行输出 `1 1`（md5 4439a7a296ee24e78e402d0cd534fa27）**；**clang23 cc=1、clangctl(gcc16 headers) cc=1**（`static assertion expression is not an integral constant expression`）；**ftlc cc=1**（`non-constant condition for static assertion`）；min/min.cpp 同。
- **FTM**：`__cpp_constexpr_exceptions` ftlc 未定义、gcc 202502L、clang 未定义（gcc 独有实现）。
- **判定依据**：三者中只有 gcc 实现本特性（clang 也拒；gcc≠clang）→ 非「gcc=clang 而 ftlc 异」的 DIFF 候选；ftlc 与 clang 一致拒绝 → 记 ftlc-unsupported（gcc 独有，no issue）。
**判定：ftlc-unsupported**
