# 15-p3309r3-constexpr-atomic — 判定: DIFF

**特性**：P3309R3 constexpr std::atomic and std::atomic_ref（C++26）
**为什么引入**：atomic/atomic_ref 的构造与 load/store/fetch_* 成为 constexpr，可在常量表达式里用 atomic。
**规范 / 文档**：ISO /mnt/sda3/diabloforum/cxx-2026-12-02/atomics.types.generic.general.html（constexpr 成员）、version.syn.html（`__cpp_lib_constexpr_atomic`）；cppreference local en/cpp/atomic.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`constexpr int f(){ std::atomic<int> a{1}; a.store(2); a.fetch_add(3); return a.load(); }` + `constexpr int r = f()` + static_assert。
- **gcc 16.2.0 cc=1**（`'constexpr int f()' called in a constant expression`）、**clang23 cc=1**、**clangctl(gcc16 headers) cc=1** —— gcc 16 与 clang 23.1.7 都未实现 P3309R3 的 constexpr atomic load/store（`__cpp_lib_constexpr_atomic` 三方 gcc/clang 均未定义）。
- **ftlc 0.5.5 cc=0，运行输出 `5`（md5 1dcca23355272056f04fe8bf20edfce0）**。
- **ftlc 的「接受」是假实现**：min/min.cpp `static_assert(f()==2)` ftlc cc=0 仅 warning `static assertion not checked: FTLC cannot evaluate 'f() == 2' [-Wstatic-assert-unchecked]`；min/probe_constexpr_var.cpp（`constexpr int r = f();`）ftlc cc=0 但运行 rc=2（运行时求值，非常量折叠）。
- **FTM**：`__cpp_lib_constexpr_atomic` 三方均未定义（非 #701 差异）。
- **判定依据**：gcc=clang 拒（上游未实现 P3309R3）、ftlc 收但常量求值未真做（#888 家族 static_assert-unchecked / #1223 constexpr 不报错家族），程序本身按 C++26 合法 → 记 DIFF（caveat：gcc/clang 未实现，非标准期望拒绝），不另开新 issue（known 家族 #888/#1223）。
**判定：DIFF**
