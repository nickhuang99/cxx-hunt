# 16-p3508r0-constexpr-memory-algorithms — 判定: 支持

**特性**：P3508R0P3369R0 constexpr for specialized memory algorithms（C++26）
**为什么引入**：uninitialized_copy/move/fill/destroy 等专门内存算法成为 constexpr，可在常量表达式构造/析构数组。
**规范 / 文档**：cppreference local: en/cpp/memory.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/（memory algorithms）、version.syn.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：constexpr `int src[3],dst[3]; std::uninitialized_copy(src,src+3,dst); std::destroy(dst,dst+3); static_assert(f()==6)`。**gcc cc=0 run 输出 `6`（md5 9ae0ea9e3c9c6e1b9b6252c8395efdc1）；ftlc cc=0 同输出同 md5**；clang23(+/usr/include/c++/11) cc=1、clangctl(+/gcc16 headers) cc=1（`static assertion expression is not an integral constant expression`）= clang 23.1.7 前端限制，非 ftlc 差异。
- **min/min.cpp**：`static_assert(f()==3)`（uninitialized_copy 2 个 int）→ gcc cc=0，clang cc=1，ftlc cc=0（ftlc 的 min 也是真算？见上：case 输出 6 与 gcc 同 → 真算）。
- **FTM**：`__cpp_lib_raw_memory_algorithms` ftlc 未定义、gcc 202411L（#701 家族）。
- **判定依据**：gcc=ftlc 一致（clang 未实现）→ 支持。

**判定：支持**
