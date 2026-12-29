# Dynamic memory allocation for over-aligned data (FTM) — P0035R4 — 判定：支持

- feature: `Dynamic memory allocation for over-aligned data (FTM)*`  paper: P0035R4
- 依据文档: cppreference `language/new.html` / `memory/new/operator_new`；ISO `[expr.new]` + `[new.delete]`（`/mnt/sda3/diabloforum/cxx-2026-12-02/expr.new.html`：对齐超过 `__STDCPP_DEFAULT_NEW_ALIGNMENT__` 的类型走 `operator new(size, align_val_t)`）
- 为什么引入: `alignas(64)` 等过对齐类型用普通 `new`/`new[]` 时，标准库必须返回满足对齐的地址（C++14 前不能保证）。

## 用例
`struct alignas(64) Over` + `new Over`、`struct alignas(32) OverArr` + `new OverArr[3]`，断言地址 `% align == 0`。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `03734c74d148a9fa2bb2b182c797f5ca`（`7 64 32 1`）→ **支持**。
边界: `alignas(128)`、`alignas(4096)`、带析构函数的 `new A[10]`（数组 cookie）、用户自定义 `operator new(size_t, std::align_val_t)` 被调用（三方均 rc=0, run=0）、构造函数抛异常路径（三方 run=0）。ftlc feature 宏 `__cpp_aligned_new 201606L` 三方一致。
